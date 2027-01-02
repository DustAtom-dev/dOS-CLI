/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: apic.h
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

#ifndef ARCH_X86_64_APIC_H
#define ARCH_X86_64_APIC_H

#include <stdint.h>
#include <stdbool.h>

#define APIC_DEFAULT_BASE    0xFEE00000u
#define APIC_MMIO_SIZE       4096u
#define APIC_VIRT_BASE       0xA0000000u
#define APIC_VECTOR_SPURIOUS 0xFFu
#define APIC_VECTOR_BASE     0x30u
#define APIC_VECTOR_TIMER    APIC_VECTOR_BASE  // reserved for APIC timer
// TODO: IPI vectors = APIC_VECTOR_BASE + 1, ... (SMP)

typedef enum apic_lvt_t {
	APIC_LVT_TIMER,
	APIC_LVT_THERMAL,
	APIC_LVT_PERF,
	APIC_LVT_LINT0,
	APIC_LVT_LINT1,
	APIC_LVT_ERROR
} apic_lvt_t;

#define APIC_LVT_TIMER_ONESHOT      ((uint32_t)0 << 17)
#define APIC_LVT_TIMER_PERIODIC     ((uint32_t)1 << 17)
#define APIC_LVT_TIMER_TSC_DEADLINE ((uint32_t)2 << 17)

bool apic_init(void);
uint32_t apic_id(void);
void apic_eoi(void);
void apic_lvt_unmask(apic_lvt_t lvt, uint32_t vector, uint32_t mode);
void apic_irq_handler(uint32_t vector);

bool apic_timer_tsc_deadline(void);
void apic_timer_start(uint32_t divisor, uint32_t initial_count, uint32_t mode);
void apic_timer_set_deadline(uint64_t tsc_deadline);
uint32_t apic_timer_count(void);

void apic_send_ipi(uint32_t dest_apic_id, uint32_t vector, uint32_t mode);

#endif
