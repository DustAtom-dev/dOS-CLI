/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: multiboot.h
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

#ifndef ARCH_I386_MULTIBOOT_H
#define ARCH_I386_MULTIBOOT_H

#include <stdint.h>

#define MULTIBOOT_MAGIC 0x36D76289  // MB2

// Bits in multiboot_info_t::flags describing which fields are valid
#define MULTIBOOT_INFO_MEM 	   (1 << 0)  // mem_lower/mem_upper are valid
#define MULTIBOOT_INFO_BOOTDEV (1 << 1)  // boot_device is valid
#define MULTIBOOT_INFO_CMDLINE (1 << 2)  // cmdline is valid
#define MULTIBOOT_INFO_MODS    (1 << 3)  // mods_count/mods_addr are valid
#define MULTIBOOT_INFO_AOUT    (1 << 4)  // aout symbol table is valid
#define MULTIBOOT_INFO_MMAP    (1 << 6)  // mmap_length/mmap_addr are valid

// Type values for a memory map entry
#define MULTIBOOT_MEMORY_AVAILABLE 1
#define MULTIBOOT_MEMORY_RESERVED  2
#define MULTIBOOT_MEMORY_ACPI      3
#define MULTIBOOT_MEMORY_NVS       4

typedef struct __attribute__((packed)) mmap_entry_t {
	// size: sizeof(mmap_entry_t) - sizeof(entry.size)

	uint32_t
	size,
	addr_low,
	addr_high,
	len_low,
	len_high,
	type;
} mmap_entry_t;

// One entry of the module list at mods_addr, valid when MULTIBOOT_INFO_MODS is set
typedef struct __attribute__((packed)) multiboot_mod_t {
	uint32_t
	mod_start,  // physical address of the module image
	mod_end,    // one past the last byte
	string;     // physical address of the NUL-terminated module name
	uint32_t reserved;
} multiboot_mod_t;

typedef struct __attribute__((packed)) multiboot_info_t {
	uint32_t
	flags,
	mem_lower,  // KiB of conventional memory below 1 MiB
	mem_upper,  // KiB of extended memory above 1 MiB
	boot_device,
	cmdline,
	mods_count,
	mods_addr;

	union {
		// a.out symbol table
		struct {
			uint32_t
			tabsize,
			strtab,
			address,
			reserved;
		} aout;

		// ELF sections
		struct {
			uint32_t
			size,
			sh_size,
			addr,
			reserved;
		} elf;
	} u;

	uint32_t
	mmap_length,  // total size in bytes of the buffer at mmap_addr
	mmap_addr,
	drives_length,
	drives_addr,
	config_table,
	boot_loader_name,
	apm_table,
	vbe_control_info,
	vbe_mode_info;

	uint16_t
	vbe_mode,
	vbe_interface_seg,
	vbe_interface_off,
	vbe_interface_len;
} multiboot_info_t;

#endif
