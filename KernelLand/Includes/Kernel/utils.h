/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: utils.h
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

#ifndef ARCH_X86_64_UTILS_H
#define ARCH_X86_64_UTILS_H

#include <stdint.h>
#include <stdbool.h>

static inline bool interrupts_enabled(void) {
	uint32_t flags;
	__asm__ volatile ("pushfl\n\tpop %0" : "=r"(flags));
	return (flags & 0x200) != 0;
}

// ECX = 0
static inline void cpuid(
	uint32_t leaf, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx
) {
	__asm__ volatile (
		"cpuid"
		: "=a"(*eax), "=b"(*ebx), "=c"(*ecx), "=d"(*edx)
		: "0"(leaf), "2"(0)
	);
}

#endif
