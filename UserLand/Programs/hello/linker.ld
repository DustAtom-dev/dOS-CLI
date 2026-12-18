/*
	Program: dOS-CLI; Module: Userland; Program: hello; File: linker.ld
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

/* Must match USER_PROGRAM_BASE in KernelLand/Includes/Kernel/addr_space.h. */
USER_BASE = 0x08048000;

ENTRY(_start)

SECTIONS
{
	. = USER_BASE;

	.text ALIGN(4K) : {
		*(.text*)
	}

	.rodata ALIGN(4K) : {
		*(.rodata*)
	}

	.data ALIGN(4K) : {
		*(.data*)
	}

	.bss ALIGN(4K) : {
		*(COMMON)
		*(.bss*)
	}

	/* TODO: This is because the loader maps whole pages. */
	. = ALIGN(4K);

	/DISCARD/ : {
		*(.comment)
		*(.eh_frame*)
	}
}
