/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: linker.ld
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

/* The bootloader will look at this image and start execution at the entry point. */
ENTRY(_start)

/* Must match KERNEL_VIRT_BASE in KernelLand/Includes/Kernel/paging.h. */
KERNEL_VIRT_BASE = 0xFFFFFFFF80000000;

/* The first 1 GiB of physical memory. */
BOOT_MAP_LIMIT = 0x40000000;

SECTIONS
{
	.bootstrap 0x00100000 : ALIGN(4K)
	{
		/*
		 * The bootloader searches the first 32 KiB of memory for the Multiboot 2 header.
		 * `KEEP` is there because nothing uses `.multiboot2`.
		 */
		KEEP(*(.multiboot2))
		*(.bootstrap)
	}

	/* Move past bootstrap. */
	. = ADDR(.bootstrap) + SIZEOF(.bootstrap);
	. += KERNEL_VIRT_BASE;

	.text BLOCK(4K) : AT(ADDR(.text) - KERNEL_VIRT_BASE) ALIGN(4K)
	{
		*(.text .text.*)
	}

	/* Read-only data. */
	.rodata BLOCK(4K) : AT(ADDR(.rodata) - KERNEL_VIRT_BASE) ALIGN(4K)
	{
		*(.rodata .rodata.*)
	}

	/* Read-write data (initialized). */
	.data BLOCK(4K) : AT(ADDR(.data) - KERNEL_VIRT_BASE) ALIGN(4K)
	{
		*(.data .data.*)
	}

	/* Read-write data (uninitialized) and the kernel stack. */
	.bss BLOCK(4K) : AT(ADDR(.bss) - KERNEL_VIRT_BASE) ALIGN(4K)
	{
		*(COMMON)
		*(.bss .bss.*)
	}

	/* The compiler may produce other sections. */
	.init BLOCK(4K) : AT(ADDR(.init) - KERNEL_VIRT_BASE) ALIGN(4K)
	{
		*(.init)
	}

	.fini BLOCK(4K) : AT(ADDR(.fini) - KERNEL_VIRT_BASE) ALIGN(4K)
	{
		*(.fini)
	}

	.eh_frame BLOCK(4K) : AT(ADDR(.eh_frame) - KERNEL_VIRT_BASE) ALIGN(4K)
	{
		*(.eh_frame)
	}

	.gcc_except_table BLOCK(4K) : AT(ADDR(.gcc_except_table) - KERNEL_VIRT_BASE) ALIGN(4K)
	{
		*(.gcc_except_table)
	}

	__kernel_phys_start = ADDR(.bootstrap);
	__kernel_end = .;
	__kernel_phys_end = __kernel_end - KERNEL_VIRT_BASE;

	ASSERT(
		__kernel_phys_end < BOOT_MAP_LIMIT,
		"kernel image does not fit in 1 GiB of physical memory"
	)
}
