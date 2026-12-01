/*
	Program: dOS-CLI; Module: Kernel; File: gdt.h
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

#ifndef ARCH_I386_GDT_H
#define ARCH_I386_GDT_H

#include <stdint.h>

extern void gdt_set(uint16_t limit, uint32_t base, uint32_t offset);  // gdt_asm.S
extern void gdt_reload_segments(void);  // gdt_asm.S

struct gdt_descriptor_t {
	uint32_t base;
	uint32_t limit;
	uint8_t access_byte;
	uint8_t flags;
} __attribute__((packed));

void gdt_init(void);

#endif