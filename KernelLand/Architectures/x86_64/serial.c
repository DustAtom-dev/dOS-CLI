/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: serial.c
	Copyright (C) 2026  DustAtom  <DustAtom.dev@proton.me>

	dOS-CLI is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	dOS-CLI is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include <Kernel/serial.h>
#include <Kernel/ports.h>
#include <Kernel/utils.h>

#define COM1_BASE           0x3F8
#define COM1_DATA           (COM1_BASE + 0)  // R: rx buffer, W: tx holding
#define COM1_IRQ_ENABLE     (COM1_BASE + 1)  // Interrupt enable (DLAB=0)
#define COM1_FIFO_CONTROL   (COM1_BASE + 2)  // FIFO control (DLAB=0)
#define COM1_LINE_CONTROL   (COM1_BASE + 3)  // Line control (DLAB=0)
#define COM1_MODEM_CONTROL  (COM1_BASE + 4)
#define COM1_LINE_STATUS    (COM1_BASE + 5)
#define COM1_MODEM_STATUS   (COM1_BASE + 6)

// Divisor latch registers (DLAB=1)
#define COM1_DIVISOR_LOW    (COM1_BASE + 0)  // Baud rate divisor bits 0-7
#define COM1_DIVISOR_HIGH   (COM1_BASE + 1)  // Baud rate divisor bits 8-15

// Line status register bits
#define LSR_DATA_READY      (1 << 0)  // Data ready in RX buffer
#define LSR_OVERRUN_ERROR   (1 << 1)  // Overrun error
#define LSR_PARITY_ERROR    (1 << 2)  // Parity error
#define LSR_FRAMING_ERROR   (1 << 3)  // Framing error
#define LSR_BREAK_INTERRUPT (1 << 4)  // Break interrupt
#define LSR_THRE            (1 << 5)  // Transmitter holding register empty
#define LSR_TSR_EMPTY       (1 << 6)  // Transmitter shift register empty
#define LSR_ERROR           (1 << 7)  // Error in FIFO

// Interrupt enable register bits
#define IER_RECEIVED_DATA   (1 << 0)  // Received data available interrupt
#define IER_THRE_EMPTY      (1 << 1)  // Transmitter holding register empty interrupt
#define IER_LINE_STATUS     (1 << 2)  // Received line status interrupt
#define IER_MODEM_STATUS    (1 << 3)  // Modem status interrupt

// FIFO control register bits
#define FCR_ENABLE          (1 << 0)  // Enable FIFOs
#define FCR_CLEAR_RX        (1 << 1)  // Clear RX FIFO
#define FCR_CLEAR_TX        (1 << 2)  // Clear TX FIFO
#define FCR_TRIGGER_1       (0 << 6)  // Trigger at 1 byte
#define FCR_TRIGGER_4       (1 << 6)  // Trigger at 4 bytes
#define FCR_TRIGGER_8       (2 << 6)  // Trigger at 8 bytes
#define FCR_TRIGGER_14      (3 << 6)  // Trigger at 14 bytes

// Line control register bits
#define LCR_DLAB            (1 << 7)  // Divisor latch access bit
#define LCR_BREAK           (1 << 6)  // Break control
#define LCR_PARITY_EVEN     (1 << 3)  // Even parity enable
#define LCR_PARITY_ENABLE   (1 << 4)  // Parity enable
#define LCR_STOP_BITS       (1 << 5)  // 2 stop bits (0 = 1 stop bit)
#define LCR_WORD_LENGTH_8   (3)       // 8-bit word length

// Ring buffer configuration
#define SERIAL_RX_BUFFER_SIZE 256
#define SERIAL_TX_BUFFER_SIZE 256

static char rx_buffer[SERIAL_RX_BUFFER_SIZE];
static volatile size_t rx_head = 0;
static volatile size_t rx_tail = 0;

static char tx_buffer[SERIAL_TX_BUFFER_SIZE];
static volatile size_t tx_head = 0;
static volatile size_t tx_tail = 0;

/*
 * Written by both the IRQ handler and the producer.
 * Must not be cached.
 */
static volatile bool tx_interrupt_enabled = false;
static bool com1_present;

static bool test_com1(void) {
	uint32_t eflags;
	__asm__ volatile ("pushfl\n\tcli\n\tpop %0" : "=r"(eflags));

	outb(COM1_IRQ_ENABLE, 0x00);
	outb(COM1_IRQ_ENABLE, 0x0F);
	const uint8_t readback = inb(COM1_IRQ_ENABLE);
	outb(COM1_IRQ_ENABLE, 0x00);

	__asm__ volatile ("push %0\n\tpopfl" :: "r"(eflags) : "cc");

	return readback == 0x0Fu;
}

bool serial_present(void) {
	return com1_present;
}

static inline size_t next_index(size_t current, size_t max) {
	return (current + 1) % max;
}

static inline bool rx_buffer_empty(void) {
	return rx_head == rx_tail;
}

static inline bool rx_buffer_full(void) {
	return next_index(rx_head, SERIAL_RX_BUFFER_SIZE) == rx_tail;
}

static inline bool tx_buffer_empty(void) {
	return tx_head == tx_tail;
}

static inline bool tx_buffer_full(void) {
	return next_index(tx_head, SERIAL_TX_BUFFER_SIZE) == tx_tail;
}

static void rx_push(char c) {
	if (!rx_buffer_full()) {
		rx_buffer[rx_head] = c;
		rx_head = next_index(rx_head, SERIAL_RX_BUFFER_SIZE);
	}
	// TODO: not drop byte if buffer is full
}

static char rx_pop(void) {
	char c = rx_buffer[rx_tail];
	rx_tail = next_index(rx_tail, SERIAL_RX_BUFFER_SIZE);
	return c;
}

static void rx_poll(void) {
	uint8_t lsr = inb(COM1_LINE_STATUS);
	if (lsr & LSR_DATA_READY) {
		rx_push((char)inb(COM1_DATA));
	} else if (lsr & (LSR_OVERRUN_ERROR | LSR_PARITY_ERROR | LSR_FRAMING_ERROR)) {
		volatile uint8_t dummy = inb(COM1_DATA);
		(void)dummy;
	}
}

static char tx_pop(void) {
	char c = tx_buffer[tx_tail];
	tx_tail = next_index(tx_tail, SERIAL_TX_BUFFER_SIZE);
	return c;
}

static void tx_drain(void) {
	while (!tx_buffer_empty()) {
		while ((inb(COM1_LINE_STATUS) & LSR_THRE) == 0);

		outb(COM1_DATA, (uint8_t)tx_pop());
	}
}

static void tx_push(char c) {
	uint32_t waits = 0;

	while (tx_buffer_full()) {
		if (interrupts_enabled() && waits++ < 64u) {
			if (!tx_interrupt_enabled) {
				outb(COM1_IRQ_ENABLE, IER_RECEIVED_DATA | IER_THRE_EMPTY);
				tx_interrupt_enabled = true;
			}
			// IRQ is draining
			__asm__ volatile ("hlt");
		} else {
			tx_drain();
		}
	}

	tx_buffer[tx_head] = c;
	tx_head = next_index(tx_head, SERIAL_TX_BUFFER_SIZE);
}

void serial_initialize(void) {
	com1_present = test_com1();
	if (!com1_present) {
		perror("serial: no UART at COM1, disabling any serial TX/RX");
		return;
	}

	// Disable all interrupts
	outb(COM1_IRQ_ENABLE, 0x00);

	// Enable DLAB to set baud rate
	outb(COM1_LINE_CONTROL, LCR_DLAB);

	// Set divisor to 3 (38400 baud)
	// baud = 115200 Hz / (16 * divisor)
	// divisor 1 = 115200, divisor 3 = 38400
	outb(COM1_DIVISOR_LOW, 0x03);   // Low byte
	outb(COM1_DIVISOR_HIGH, 0x00);  // High byte

	// 8N1: 8 data bits; no parity; 1 stop bit
	outb(COM1_LINE_CONTROL, LCR_WORD_LENGTH_8);

	// Enable and clear FIFOs; set trigger to 1 byte (optimize latency)
	outb(COM1_FIFO_CONTROL, FCR_ENABLE | FCR_CLEAR_RX | FCR_CLEAR_TX | FCR_TRIGGER_1);

	// Assert DTR and RTS; clear Out2
	outb(COM1_MODEM_CONTROL, 0x0B);  // DTR | RTS | Out2

	// Enable received data and THRE empty interrupts
	outb(COM1_IRQ_ENABLE, IER_RECEIVED_DATA | IER_THRE_EMPTY);

	// Unmask IRQ4 (bit 4) for master PIC
	uint8_t mask = inb(0x21);
	outb(0x21, (uint8_t)(mask & ~(1 << 4)));

	tx_interrupt_enabled = true;
}

void serial_irq_handler(void) {
	if (!com1_present) {
		return;
	}

	uint8_t lsr = inb(COM1_LINE_STATUS);

	// Handle received data (bit 0)
	if (lsr & LSR_DATA_READY) {
		char c = (char)inb(COM1_DATA);
		rx_push(c);
	}

	// Handle THRE empty (bit 5)
	if (lsr & LSR_THRE) {
		while (!tx_buffer_empty() && (inb(COM1_LINE_STATUS) & LSR_THRE)) {
			outb(COM1_DATA, (uint8_t)tx_pop());
		}
		if (tx_buffer_empty() && tx_interrupt_enabled) {
			outb(COM1_IRQ_ENABLE, IER_RECEIVED_DATA);
			tx_interrupt_enabled = false;
		}
	}

	// Handle errors (bits 1-3)
	if (lsr & (LSR_OVERRUN_ERROR | LSR_PARITY_ERROR | LSR_FRAMING_ERROR)) {
		// Clear errors
		volatile uint8_t dummy = inb(COM1_DATA);
		(void)dummy;
		// TODO: Could log errors somewhere
	}
}

/* TTY --> Serial conversions */
void serial_putchar(char c) {
	if (!com1_present) {
		return;
	}

	if (c == '\n') {
		tx_push('\r');
		tx_push('\n');
	} else if (c == '\b') {
		tx_push('\b');
		tx_push(' ');
		tx_push('\b');
	} else {
		tx_push(c);
	}

	tx_interrupt_enabled = true;
	outb(COM1_IRQ_ENABLE, IER_RECEIVED_DATA | IER_THRE_EMPTY);
}

void serial_write(const char* data, size_t size) {
	for (size_t i = 0; i < size; i++) {
		serial_putchar(data[i]);
	}
}

void serial_writestring(const char* data) {
	size_t len = 0;
	while (data[len]) len++;
	serial_write(data, len);
}

void serial_flush(void) {
	if (!com1_present) {
		return;
	}

	uint32_t eflags;
	__asm__ volatile ("pushfl\n\tcli\n\tpop %0" : "=r"(eflags));

	tx_drain();

	// Evict the byte in the shift register out
	while ((inb(COM1_LINE_STATUS) & LSR_TSR_EMPTY) == 0);

	__asm__ volatile ("push %0\n\tpopfl" :: "r"(eflags) : "cc");
}

int serial_kbhit(void) {
	if (!com1_present) {
		return 0;
	}

	return !rx_buffer_empty();
}

char serial_getchar(void) {
	if (!com1_present) {
		return 0;
	}

	// Wait until a character is available
	while (rx_buffer_empty()) {
		if (interrupts_enabled()) {
			// IRQ path (no poll)
			__asm__ volatile ("hlt");
		} else {
			// Interrupts disabled, no choice but to poll
			rx_poll();
		}
	}
	return rx_pop();
}

int serial_getchar_nonblock(void) {
	if (!com1_present) {
		return -1;
	}

	if (rx_buffer_empty()) {
		return -1;  // EOF or no data
	}
	return (unsigned char)rx_pop();
}
