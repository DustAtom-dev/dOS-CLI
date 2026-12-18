/*
	Program: dOS-CLI; Module: Kernel; File: panic.c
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

#include <Kernel/console.h>
#include <Kernel/panic.h>
#include <Kernel/serial.h>

__attribute__((__noreturn__)) void panic(const char* reason) {
	console_writestring("kernel: panic: ");
	console_writestring(reason);
	console_writestring("\n");

	// Get the logs
	serial_flush();

	for (;;) {
		__asm__ volatile ("cli; hlt");
	}
}
