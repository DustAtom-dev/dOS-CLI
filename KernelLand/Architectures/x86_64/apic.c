/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: apic.c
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

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include <Kernel/apic.h>
#include <Kernel/msr.h>
#include <Kernel/paging.h>
#include <Kernel/time.h>
#include <Kernel/utils.h>

/*
 * IA32_APIC_BASE MSR (0x1B).
 * Bit 11 = enable xAPIC;
 * Bits 31:12 = base.
 */
#define MSR_IA32_APICBASE   0x1Bu
#define APIC_BASE_ENABLE    ((uint64_t)1 << 11)
#define APIC_BASE_ADDR_MASK ((uint64_t)0xfffff << 12)

/*
 * IA32_TSC_DEADLINE MSR: put the timer in TSC-deadline mode.
 */
#define MSR_IA32_TSC_DEADLINE 0x6E0u

/*
 * Local APIC register offsets.
 * (Intel SDM Vol.3A ch.10 | Linux apicdef.h).
 * (yes, I steal code...)
 */
#define APIC_REG_ID      0x020u
#define APIC_REG_LVR     0x030u
#define APIC_REG_EOI     0x0B0u
#define APIC_REG_SPIV    0x0F0u
#define APIC_REG_LVTT    0x320u
#define APIC_REG_LVTTHMR 0x330u
#define APIC_REG_LVTPC   0x340u
#define APIC_REG_LVT0    0x350u
#define APIC_REG_LVT1    0x360u
#define APIC_REG_LVTERR  0x370u
#define APIC_REG_TMICT   0x380u
#define APIC_REG_TMCCT   0x390u
#define APIC_REG_TDCR    0x3E0u

// SPIV bits
#define SPIV_ENABLE      ((uint32_t)1 << 8)
#define APIC_VECTOR_MASK 0xFFu

// LVT bits
#define LVT_MASKED       ((uint32_t)1 << 16)
#define LVT_DELIV_EXTINT ((uint32_t)7 << 8)

static volatile uint32_t* apic_mmio;  // mapped MMIO page
static uint32_t local_apic_id;        // APIC ID

/*
 * LVT selector = register offset.
 * (nota. compat.: gnu11).
 */
static const uint32_t lvt_offset[] = {
	[APIC_LVT_TIMER]   = APIC_REG_LVTT,
	[APIC_LVT_THERMAL] = APIC_REG_LVTTHMR,
	[APIC_LVT_PERF]    = APIC_REG_LVTPC,
	[APIC_LVT_LINT0]   = APIC_REG_LVT0,
	[APIC_LVT_LINT1]   = APIC_REG_LVT1,
	[APIC_LVT_ERROR]   = APIC_REG_LVTERR,
};

static bool apic_present(void) {
	uint32_t eax = 0;
	uint32_t ebx = 0;
	uint32_t ecx = 0;
	uint32_t edx = 0;
	cpuid(1, &eax, &ebx, &ecx, &edx);
	return (edx & ((uint32_t)1 << 9)) != 0;  // bit 9: on-chip APIC
}

static uint32_t apic_read(uint32_t offset) {
	return apic_mmio[offset >> 2];
}

static void apic_write(uint32_t offset, uint32_t value) {
	apic_mmio[offset >> 2] = value;
}

uint32_t apic_id(void) {
	return local_apic_id;
}

void apic_eoi(void) {
	apic_write(APIC_REG_EOI, 0);
}

bool apic_init(void) {
	if (!apic_present()) {
		perror("apic: no controller detected");
		return false;
	}

	// Get the base from the MSR (bits 31:12)
	const uint64_t apic_base_msr = msr_read(MSR_IA32_APICBASE);
	uint32_t base = (uint32_t)(apic_base_msr & APIC_BASE_ADDR_MASK);
	if (base == 0) {
		// Fallback
		base = APIC_DEFAULT_BASE;
	}

	// Map the uncached MMIO page into the kernel dir
	// Must run before any address space creation because user programs need to inherit this
	page_map(APIC_VIRT_BASE, base, PTE_KERNEL | PTE_NOCACHE | PTE_WRITETHROUGH);
	apic_mmio = (volatile uint32_t*)(uintptr_t)APIC_VIRT_BASE;

	// Enable xAPIC (MSR bit 11)
	msr_write(MSR_IA32_APICBASE, apic_base_msr | APIC_BASE_ENABLE);

	// Enable the spurious-interrupt vector
	apic_write(APIC_REG_SPIV, APIC_VECTOR_SPURIOUS | SPIV_ENABLE);

	// Mask the LVTs that are not handled yet
	apic_write(APIC_REG_LVTT,    LVT_MASKED);
	apic_write(APIC_REG_LVTTHMR, LVT_MASKED);
	apic_write(APIC_REG_LVTPC,   LVT_MASKED);
	apic_write(APIC_REG_LVTERR,  LVT_MASKED);
	apic_write(APIC_REG_LVT0, LVT_DELIV_EXTINT);
	apic_write(APIC_REG_LVT1, LVT_MASKED);

	local_apic_id = (apic_read(APIC_REG_ID) >> 24) & APIC_VECTOR_MASK;

	printf("apic: enabled, local id 0x%X\n", (unsigned)apic_id());
	return true;
}

void apic_lvt_unmask(apic_lvt_t lvt, uint32_t vector, uint32_t mode) {
	const uint32_t offset = lvt_offset[lvt];

	// Clear the mask bit
	apic_write(offset, (vector & APIC_VECTOR_MASK) | (mode & ~LVT_MASKED));
}

void apic_irq_handler(uint32_t vector) {
	if (vector == APIC_VECTOR_SPURIOUS) {
		// No in-service bit, no EOI
		return;
	}

	if (vector == APIC_VECTOR_TIMER) {
		apic_eoi();
		time_tick();
		return;
	}

	/*
	 * TODO:
	 * - IPI vector not handled yet (LVT masked).
	 */
}

bool apic_timer_tsc_deadline(void) {
	uint32_t eax = 0;
	uint32_t ebx = 0;
	uint32_t ecx = 0;
	uint32_t edx = 0;
	cpuid(1, &eax, &ebx, &ecx, &edx);
	return (ecx & ((uint32_t)1 << 24)) != 0;  // bit 24: TSC-deadline timer
}

void apic_timer_start(uint32_t divisor, uint32_t initial_count, uint32_t mode) {
	apic_write(APIC_REG_TDCR, divisor);
	apic_lvt_unmask(APIC_LVT_TIMER, APIC_VECTOR_TIMER, mode);
	apic_write(APIC_REG_TMICT, initial_count);
}

void apic_timer_set_deadline(uint64_t tsc_deadline) {
	msr_write(MSR_IA32_TSC_DEADLINE, tsc_deadline);
}

uint32_t apic_timer_count(void) {
	// sizeof(counter) = 24 bits
	return apic_read(APIC_REG_TMCCT) & 0xFFFFFFu;
}

void apic_send_ipi(uint32_t dest_apic_id, uint32_t vector, uint32_t mode) {
	(void)dest_apic_id;
	(void)vector;
	(void)mode;
	/*
	 * TODO:
	 * write ICR (0x300) + ICR2 (0x310) to send the IPI.
	 */
}
