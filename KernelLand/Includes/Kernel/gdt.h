/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: gdt.h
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

#ifndef ARCH_X86_64_GDT_H
#define ARCH_X86_64_GDT_H

#include <stdint.h>

#define KERNEL_CODE_SELECTOR 0x08
#define KERNEL_DATA_SELECTOR 0x10
#define USER_CODE_SELECTOR   0x18
#define USER_DATA_SELECTOR   0x20
#define TSS_SELECTOR         0x28

#define USER_CODE_RPL3 (USER_CODE_SELECTOR | 3)
#define USER_DATA_RPL3 (USER_DATA_SELECTOR | 3)

extern void gdt_set(uint16_t limit, uint32_t base, uint32_t offset);  // gdt_asm.S
extern void gdt_reload_segments(void);  // gdt_asm.S

struct gdt_descriptor_t {
	uint32_t
	base,
	limit;
	uint8_t
	access_byte,
	flags;
} __attribute__((packed));

struct tss_t {
	uint32_t
	prev_tss,
	esp0,
	ss0,
	esp1,
	ss1,
	esp2,
	ss2,
	cr3,
	eip,
	eflags,
	eax,
	ecx,
	edx,
	ebx,
	esp,
	ebp,
	esi,
	edi,
	es,
	cs,
	ss,
	ds,
	fs,
	gs,
	ldt;
	uint16_t
	trap,
	iomap_base;
} __attribute__((packed));

void tss_init(void);
void gdt_init(void);

#endif
