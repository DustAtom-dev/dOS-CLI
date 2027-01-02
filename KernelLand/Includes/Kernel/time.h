/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: time.h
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

#ifndef ARCH_X86_64_TIME_H
#define ARCH_X86_64_TIME_H

#include <stdint.h>
#include <stdbool.h>

// Time Stamp Counter.
static inline uint64_t tsc_read(void) {
	uint32_t low;
	uint32_t high;
	__asm__ volatile ("rdtsc" : "=a"(low), "=d"(high));
	return ((uint64_t)high << 32) | low;
}

bool time_init(bool apic_present);
void time_on_pit_tick(void);
void time_tick(void);
uint64_t time_uptime_ns(void);
bool time_calibrated(void);
uint64_t time_tsc_hz(void);
void time_report(void);
void time_sleep_ms(uint32_t ms);

#endif
