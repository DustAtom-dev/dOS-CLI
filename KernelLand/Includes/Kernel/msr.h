/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: msr.h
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

#ifndef ARCH_X86_64_MSR_H
#define ARCH_X86_64_MSR_H

#include <stdint.h>

/*
 * Model-Specific Register access.
 *
 * On i386 the 64-bit value is split across EDX:EAX, so the operands are
 * given separately with "=a"/"=d". "A" (edx:eax) is *x86-64* only.
 */

static inline uint64_t msr_read(uint32_t msr) {
	uint32_t low;
	uint32_t high;
	__asm__ volatile ("rdmsr" : "=a"(low), "=d"(high) : "c"(msr));
	return ((uint64_t)high << 32) | low;
}

static inline void msr_write(uint32_t msr, uint64_t value) {
	const uint32_t low  = (uint32_t)value;
	const uint32_t high = (uint32_t)(value >> 32);
	__asm__ volatile ("wrmsr" :: "c"(msr), "a"(low), "d"(high));
}

#endif
