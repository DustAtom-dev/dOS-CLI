/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: console.c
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
#include <string.h>

#include <Kernel/console.h>
#include <Kernel/tty.h>
#include <Kernel/serial.h>
#include <Kernel/utils.h>

#define CONSOLE_MAX_INPUT_DEVICES 2

static const struct input_device_t* input_devices[CONSOLE_MAX_INPUT_DEVICES];
static size_t input_device_count;

// Sync serial and TTY

void console_putchar(char c) {
	terminal_putchar(c);
	serial_putchar(c);
}

void console_write(const char* data, size_t size) {
	terminal_write(data, size);
	serial_write(data, size);
}

void console_writestring(const char* data) {
	console_write(data, strlen(data));
}

static int serial_dev_kbhit(void) {
	return serial_kbhit();
}

static char serial_dev_getchar(void) {
	return (char)serial_getchar_nonblock();
}

static const struct input_device_t serial_device = {
	.name = "serial",
	.kbhit = serial_dev_kbhit,
	.getchar_nonblock = serial_dev_getchar,
};

void console_init(void) {
	input_device_count = 0;
	// TODO: register PS/2 keyboard
	console_register_input(&serial_device);
}

void console_register_input(const struct input_device_t* dev) {
	if (input_device_count < CONSOLE_MAX_INPUT_DEVICES) {
		input_devices[input_device_count++] = dev;
	}
}

int console_kbhit(void) {
	for (size_t i = 0; i < input_device_count; i++) {
		if (input_devices[i]->kbhit()) {
			return 1;
		}
	}
	return 0;
}

int console_getchar(void) {
	for (;;) {
		for (size_t i = 0; i < input_device_count; i++) {
			if (input_devices[i]->kbhit()) {
				return (unsigned char)input_devices[i]->getchar_nonblock();
			}
		}

		if (interrupts_enabled()) {
			// IRQ
			__asm__ volatile ("hlt");
		}
	}
}
