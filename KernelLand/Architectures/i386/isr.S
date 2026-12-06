/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: isr.S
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

.text
.global isr_common
.type isr_common, @function

isr_common:
    pushal  # eax, ecx, edx, ebx, esp, ebp, esi, edi
    push %ds
    push %es
    push %fs
    push %gs

    mov $0x10, %ax  # kernel data selector (GDT index 2)
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs

    push %esp  # pass the pointer to struct regs as an argument
    call isr_dispatch
    add $4, %esp

    pop %gs
    pop %fs
    pop %es
    pop %ds
    popal
    add $8, %esp  # drop vector number and error code
    iret
