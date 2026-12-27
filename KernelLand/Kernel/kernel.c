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

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include <Kernel/tty.h>
#include <Kernel/serial.h>
#include <Kernel/console.h>
#include <Kernel/gdt.h>
#include <Kernel/idt.h>
#include <Kernel/paging.h>
#include <Kernel/pci.h>
#include <Kernel/pic.h>
#include <Kernel/apic.h>
#include <Kernel/time.h>
#include <Kernel/memory.h>
#include <Kernel/addr_space.h>
#include <Kernel/elf.h>
#include <Kernel/panic.h>

#include <sys/errno.h>

#include "multiboot.h"

extern void user_mode_enter(
	uint32_t eip, uint32_t user_cs, uint32_t user_esp, uint32_t user_ss, uint32_t eflags
) __attribute__((__noreturn__));  // userland.S

// Interrupts on plus the reserved bit 1
#define USER_EFLAGS 0x202

// Marks things used
static void reserve_module(const multiboot_mod_t* mod) {
	const uint32_t first = mod->mod_start / PAGE_SIZE;
	const uint32_t last = (mod->mod_end + PAGE_SIZE - 1) / PAGE_SIZE;

	for (uint32_t frame = first; frame < last; frame++) {
		frame_mark_used(frame);
	}
}

static const multiboot_mod_t* first_module(void) {
	const multiboot_info_t* const info =
		(const multiboot_info_t*)(uintptr_t)bootstrap_mboot_info;

	if ((info->flags & MULTIBOOT_INFO_MODS) == 0 || info->mods_count == 0) {
		return NULL;
	}

	const multiboot_mod_t* const mods = (const multiboot_mod_t*)(uintptr_t)info->mods_addr;
	if ((uint32_t)(uintptr_t)mods >= LINEAR_MAP_LIMIT) {
		return NULL;
	}

	const multiboot_mod_t* const mod = &mods[0];
	if (mod->mod_end <= mod->mod_start || mod->mod_end > LINEAR_MAP_LIMIT) {
		return NULL;
	}

	return mod;
}

/*
 * Loads a multiboot module into a new address space and runs it in ring 3.
 * Returns false when the module could not be started.
 */
static bool run_module(const multiboot_mod_t* mod) {
	reserve_module(mod);

	const void* const image = paging_frame_virt(mod->mod_start);
	const size_t image_size = mod->mod_end - mod->mod_start;

	struct addr_space_t* const space = addr_space_create();
	if (space == NULL) {
		errno = ENOMEM;
		perror("userland: no memory for the address space");
		return false;
	}

	const uint32_t stack_top = addr_space_map_stack(space, USER_STACK_PAGES);
	if (stack_top == 0) {
		errno = ENOMEM;
		perror("userland: no memory for the user stack");
		addr_space_destroy(space);
		return false;
	}

	const int entry = elf_load(space, image, image_size);
	if (entry < 0) {
		errno = EINVAL;
		perror("userland: module is not a loadable static ELF32 executable");
		addr_space_destroy(space);
		return false;
	}

	addr_space_switch(space);

	printf("userland: entering ring 3 at 0x%X\n", (unsigned)entry);
	serial_flush();

	user_mode_enter(
		(uint32_t)entry,
		USER_CODE_RPL3,
		stack_top,
		USER_DATA_RPL3,
		USER_EFLAGS
	);

	__builtin_unreachable();
}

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
	puts("Initializing console layer...");
	console_init();
	puts("Scanning the PCI bus...");
	pci_scan();
	puts("Initializing local APIC...");
	const bool apic_ok = apic_init();
	puts("Starting the clock...");
	time_init(apic_ok);
	__asm__ volatile ("sti");
	puts("Init sequence complete!\n");

	serial_flush();
	time_report();

	// For CI/CD
	// IMPORTANT: Move it when necessary
	puts("CI/CD:BOOT_OK");

	/*
	 * The shell is init. There is no fallback.
	 */
	const multiboot_mod_t* const mod = first_module();
	if (mod == NULL) {
		panic("no init module in the multiboot image");
	}
	if (!run_module(mod)) {
		panic("init failed to start");
	}
}
