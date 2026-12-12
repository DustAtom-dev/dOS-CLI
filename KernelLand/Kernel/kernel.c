/*
	Program: dOS-CLI; Module: Kernel; File: kernel.c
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

#include <stdio.h>

#include <Kernel/tty.h>
#include <Kernel/serial.h>
#include <Kernel/gdt.h>
#include <Kernel/idt.h>
#include <Kernel/paging.h>
#include <Kernel/pic.h>

void kernel_main(void) {
	terminal_initialize();
	puts("Initializing IDT...");
	idt_init();
	puts("Enabling Paging...");
	paging_init();
	puts("Initializing TSS...");
	tss_init();
	puts("Initializing GDT...");
	gdt_init();
	puts("Mapping PIC...");
	pic_remap();
	puts("Initializing COM1 serial port...");
	serial_initialize();
	__asm__ volatile ("sti");
	puts("Init sequence complete!\n");

	serial_writestring("Serial test test test test test!\n");
	serial_writestring("This is a long message omg omg omg !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
	serial_flush();

	for (;;) {
		__asm__ volatile ("hlt");
	}
}
