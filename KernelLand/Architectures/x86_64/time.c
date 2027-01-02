/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: time.c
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

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include <Kernel/time.h>
#include <Kernel/apic.h>
#include <Kernel/console.h>
#include <Kernel/pit.h>
#include <Kernel/utils.h>

/*
 * Calibration divider.
 * 1193182 / 512 = 2330 Hz;
 * delta_t(IRQ0) = 429 us.
 */
#define PIT_CAL_DIVISOR 512u
// ~8 ms
#define PIT_CAL_SAMPLES 20u
// ~8 ms @ 30 MHz; ~67 ms @ 4GHz
#define REPORT_WAIT_TICKS ((uint64_t)1 << 28)
#define APIC_TICK_HZ 1000u
#define APIC_COUNT_MAX 0xFFFFFFu

static const uint32_t tdcr_configs[] = { 0, 8, 1, 2, 3 };
static const uint32_t tdcr_divides[] = { 2, 1, 4, 8, 16 };

static uint64_t tsc_boot;
static volatile uint64_t tsc_hz;
static uint64_t apic_bus_hz;

static volatile bool calibrated;
static volatile const char* arm_failure;

static bool apic_ok;
static bool tsc_deadline_mode;
static uint64_t deadline_tsc;

static uint32_t pit_seen;
static uint64_t calib_tsc;
static uint32_t calib_apic;

static bool tsc_present(void) {
	uint32_t eax = 0;
	uint32_t ebx = 0;
	uint32_t ecx = 0;
	uint32_t edx = 0;
	cpuid(1, &eax, &ebx, &ecx, &edx);
	return (edx & ((uint32_t)1 << 4)) != 0;  // bit 4: time stamp counter
}

/* Programs a 1 ms tick. */
static void arm_timer(void) {
	if (!apic_ok) {
		return;
	}

	if (tsc_deadline_mode) {
		const uint64_t period = tsc_hz / APIC_TICK_HZ;
		deadline_tsc = tsc_read() + period;
		apic_lvt_unmask(APIC_LVT_TIMER, APIC_VECTOR_TIMER, APIC_LVT_TIMER_TSC_DEADLINE);
		apic_timer_set_deadline(deadline_tsc);
		return;
	}

	if (apic_bus_hz == 0) {
		arm_failure = "could not measure the APIC bus clock";
		return;
	}

	for (size_t i = 0; i < sizeof(tdcr_divides) / sizeof(tdcr_divides[0]); i++) {
		const uint64_t rate = apic_bus_hz / tdcr_divides[i];
		if (rate < APIC_TICK_HZ) {
			continue;
		}

		const uint64_t count = rate / APIC_TICK_HZ - 1;
		if (count > APIC_COUNT_MAX) {
			continue;
		}

		apic_timer_start(tdcr_configs[i], (uint32_t)count, APIC_LVT_TIMER_PERIODIC);
		return;
	}

	arm_failure = "no divide config reaches a 1 ms tick";
}

bool time_init(bool apic_present) {
	apic_ok = apic_present;

	if (!tsc_present()) {
		console_writestring("time: no TSC detected, timer disabled\n");
		return false;
	}

	tsc_boot = tsc_read();

	tsc_deadline_mode = apic_ok && apic_timer_tsc_deadline();
	if (apic_ok && !tsc_deadline_mode) {
		console_writestring("time: no TSC-deadline timer, using the count-divisor timer\n");
	}

	if (apic_ok && !tsc_deadline_mode) {
		apic_timer_start(0, APIC_COUNT_MAX, APIC_LVT_TIMER_ONESHOT);
	}

	pit_start_rate(PIT_CAL_DIVISOR);
	return true;
}

void time_on_pit_tick(void) {
	if (calibrated) {
		return;
	}

	const uint64_t now = tsc_read();

	if (pit_seen == 0) {
		calib_tsc = now;
		if (apic_ok && !tsc_deadline_mode) {
			calib_apic = apic_timer_count();
		}
	}

	pit_seen++;
	if (pit_seen < PIT_CAL_SAMPLES) {
		return;
	}

	pit_stop_rate();

	const uint64_t span = now - calib_tsc;
	if (span == 0) {
		arm_failure = "no TSC elapsed during calibration";
		return;
	}

	const uint64_t periods = (uint64_t)PIT_CAL_DIVISOR * (PIT_CAL_SAMPLES - 1);
	const uint64_t hz = span * PIT_BASE_HZ / periods;
	tsc_hz = hz;

	if (apic_ok && !tsc_deadline_mode) {
		const uint32_t last = apic_timer_count();
		const uint32_t elapsed = (calib_apic - last) & APIC_COUNT_MAX;
		apic_bus_hz = (uint64_t)elapsed * hz * 2 / span;
	}

	calibrated = true;
	arm_timer();
}

void time_tick(void) {
	const uint64_t now = tsc_read();

	if (!tsc_deadline_mode) {
		return;
	}

	const uint64_t hz = tsc_hz;
	const uint64_t period = hz / APIC_TICK_HZ;

	deadline_tsc += period;

	if (deadline_tsc <= now) {
		// Late or never armed
		deadline_tsc = now + period;
	}

	apic_timer_set_deadline(deadline_tsc);
}

uint64_t time_uptime_ns(void) {
	if (!calibrated) {
		return 0;
	}

	const uint64_t hz = tsc_hz;
	const uint64_t ticks = tsc_read() - tsc_boot;
	const uint64_t seconds = ticks / hz;
	const uint64_t rest = ticks % hz;

	return seconds * 1000000000ull + rest * 1000000000ull / hz;
}

bool time_calibrated(void) {
	return calibrated;
}

uint64_t time_tsc_hz(void) {
	return tsc_hz;
}

void time_report(void) {
	if (!apic_ok) {
		console_writestring("time: no local APIC, timer disabled\n");
		return;
	}

	if (!tsc_present()) {
		// time_init() already reported it
		return;
	}

	const uint64_t wait_until = tsc_read() + REPORT_WAIT_TICKS;

	// Wait
	while (!calibrated && arm_failure == NULL && tsc_read() < wait_until);

	if (arm_failure != NULL) {
		printf("time: %s\n", (const char*)arm_failure);
		return;
	}

	if (!calibrated) {
		printf(
			"time: calibration did not complete (%u/%u IRQ0)\n",
			(unsigned)pit_seen,
			(unsigned)PIT_CAL_SAMPLES
		);
		return;
	}

	const uint64_t hz = tsc_hz;

	printf("time: TSC %u kHz, ", (unsigned)(hz / 1000u));
	if (tsc_deadline_mode) {
		console_writestring("apic: TSC-deadline\n");
	} else {
		printf("apic: %u kHz bus\n", (unsigned)(apic_bus_hz / 1000u));
	}
}

void time_sleep_ms(uint32_t ms) {
	if (!calibrated) {
		return;
	}

	const uint64_t hz = tsc_hz;
	const uint64_t target = tsc_read() + (uint64_t)ms * hz / 1000u;

	const bool can_halt = apic_ok && arm_failure == NULL && interrupts_enabled();

	while ((int64_t)(tsc_read() - target) < 0) {
		if (can_halt) {
			__asm__ volatile ("hlt");
		} else {
			__asm__ volatile ("" ::: "memory");
		}
	}
}
