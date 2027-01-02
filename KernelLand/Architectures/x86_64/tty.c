/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: tty.c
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

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include <Kernel/tty.h>

#include "vga.h"

#define OV_LINEFEED 1
#define OV_TXTWRAP  2

static const size_t VGA_WIDTH = 80;
static const size_t VGA_HEIGHT = 25;
static uint16_t* VGA_MEMORY = (uint16_t*)0xB8000;

static size_t terminal_row;
static size_t terminal_column;
static uint8_t terminal_color;
static uint16_t* terminal_buffer;

void terminal_initialize(void) {
	terminal_row = 0;
	terminal_column = 0;
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
	terminal_buffer = VGA_MEMORY;
	terminal_clear();
}

void terminal_clear(void) {
	terminal_row = 0;
	terminal_column = 0;
	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', terminal_color);
		}
	}
}

void terminal_setcolor(uint8_t color) {
	terminal_color = color;
}

void terminal_putentryat(unsigned char c, uint8_t color, size_t x, size_t y) {
	const size_t index = y * VGA_WIDTH + x;
	terminal_buffer[index] = vga_entry(c, color);
}

void terminal_scroll(void) {
	// Scroll all lines
	for (size_t y = 1; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			const size_t previous_index = (y - 1) * VGA_WIDTH + x;
			// The current line is the next
			// In other words, the previous is the current
			terminal_buffer[previous_index] = terminal_buffer[index];
		}
	}

	// Clear last line
	for (size_t x = 0; x < VGA_WIDTH; x++) {
		const size_t index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
		terminal_buffer[index] = vga_entry(' ', terminal_color);
	}
}

static void _resolve_overflow(int flags) {
	const bool operation_newline = flags & OV_LINEFEED;
	const bool operation_wrapping = flags & OV_TXTWRAP;

	if (operation_newline && operation_wrapping) {
		// Vertical overflow caused by out-of-screen newline because of text wrapping
		terminal_column = 0;
		terminal_row = VGA_HEIGHT - 1;  // ensure we are at the last line
		terminal_scroll();
	} else if (operation_newline) {
		// Vertical overflow caused by out-of-screen newline
		terminal_row = VGA_HEIGHT - 1;
		terminal_scroll();
	} else {
		// Horizontal line overflow
		terminal_column = 0;
		terminal_row++;
	}
}

static void terminal_backspace(void) {
	if (terminal_column == 0) {
		// Go up if we are NOT at the top and at the left of the screen

		if (terminal_row == 0) {
			return;  // nothing left of the cursor; ignore
		}

		terminal_row--;
		terminal_column = VGA_WIDTH - 1;
	} else {
		// Go left
		terminal_column--;
	}
	terminal_putentryat(' ', terminal_color, terminal_column, terminal_row);
}

void terminal_putchar(char c) {
	unsigned char uc = (unsigned char)c;
	if (uc == '\n') {
		terminal_column = 0;
		if (++terminal_row >= VGA_HEIGHT) {
			_resolve_overflow(OV_LINEFEED);
		}
	
	} else if (uc == '\t') {
		terminal_writestring("    ");

	} else if (uc == '\r') {
		terminal_column = 0;

	} else if (uc == '\b' || uc == 0x7F) {
		// \b and DEL (0x7F)
		terminal_backspace();

	} else {
		terminal_putentryat(uc, terminal_color, terminal_column, terminal_row);
		if (++terminal_column >= VGA_WIDTH) {
			if (terminal_row == VGA_HEIGHT - 1) {
				// Both width and height overflow
				_resolve_overflow(OV_TXTWRAP | OV_LINEFEED);
				return;
			}

			// Only width overflows
			_resolve_overflow(OV_TXTWRAP);
		}
	}
}

void terminal_write(const char* data, size_t size) {
	for (size_t i = 0; i < size; i++) {
		terminal_putchar(data[i]);
	}
}

void terminal_writestring(const char* data) {
	terminal_write(data, strlen(data));
}
