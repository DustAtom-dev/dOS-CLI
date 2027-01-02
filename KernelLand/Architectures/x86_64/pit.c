/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: pit.c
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

#include <stdint.h>

#include <Kernel/pit.h>
#include <Kernel/ports.h>
#include <Kernel/time.h>

#define PIT_DATA_PORT    0x40u
#define PIT_COMMAND_PORT 0x43u

/*
 * Command (8 bits):
 *   [7:6] (2 bits):
 *   Channel
 *     - 00 = channel 0.
 *   [5:4] (2 bits):
 *   Access mode
 *     - 11 = low then high byte.
 *   [3:1] (3 bits):
 *   Operating mode
 *     - 010 = rate generator.
 *   [0] (1 bit):
 *   Numbering
 *     - 0 = binary.
 */
#define PIT_CMD_CH0_RATE 0x34u

#define PIC1_MASK 0x21u
#define PIC1_IRQ0 ((uint8_t)1 << 0)

void pit_start_rate(uint16_t divisor) {
	outb(PIT_COMMAND_PORT, PIT_CMD_CH0_RATE);
	outb(PIT_DATA_PORT, (uint8_t)(divisor & 0xFFu));
	outb(PIT_DATA_PORT, (uint8_t)(divisor >> 8));

	// Unmask IRQ0 (bit 0) on the master PIC
	outb(PIC1_MASK, (uint8_t)(inb(PIC1_MASK) & (uint8_t)~PIC1_IRQ0));
}

void pit_stop_rate(void) {
	// Mask IRQ0 (bit 0) on the master PIC
	outb(PIC1_MASK, (uint8_t)(inb(PIC1_MASK) | PIC1_IRQ0));
}

void pit_irq_handler(void) {
	time_on_pit_tick();
}
