/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: console.h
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

#ifndef _KERNEL_CONSOLE_H
#define _KERNEL_CONSOLE_H

#include <stddef.h>

struct input_device_t {
	const char* name;
	int (*kbhit)(void);              // != 0 if char is ready
	char (*getchar_nonblock)(void);  // pop 1 char
};

void console_init(void);
void console_register_input(const struct input_device_t* dev);

void console_putchar(char c);
void console_write(const char* data, size_t size);
void console_writestring(const char* data);

int console_kbhit(void);
int console_getchar(void);

#endif
