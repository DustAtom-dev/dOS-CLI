/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: boot.S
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

# Declare constants for the multiboot header
.set ALIGN,	1<<0			     # align loaded modules on page boundaries
.set MEMINFO,  1<<1			     # provide memory map
.set FLAGS,	ALIGN | MEMINFO      # this is the Multiboot 'flag' field
.set MAGIC,	0x1BADB002	         # 'magic number' lets bootloader find the header
.set CHECKSUM, -(MAGIC + FLAGS)  # checksum of above, to prove we are multiboot

/*
 * This section is linked at its physical address (linker.ld gives .bootstrap no
 * VMA offset), and the section is identity mapped by section .bootstrap below
 * (so symbols are reachable at all time).
 *
 * Without the 'a' flag of "awx", GNU creates the section with sh_flags 0, so
 * non-ALLOC, that means no PT_LOAD segment: not bootable.
 * `grub-file --is-x86-multiboot surprisingly` still passes without it.
 */

.section .bootstrap, "awx", @progbits

.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

# Make entries within [start_entry, 1024) virtually-mapped like so:
# (table's PD slot base) + i*4096 = phys_base + (i - start_entry) * 4096
.macro build_pt table, start_entry, phys_base
	movl $\table, %edi
	movl $\start_entry, %ecx
	movl $\phys_base, %eax
	orl $0x00000003, %eax  # present | writable
	movl %ecx, %edx
	shll $2, %edx
	addl %edx, %edi
1:	movl %eax, (%edi)
	addl $0x00001000, %eax
	addl $0x00000004, %edi
	incl %ecx
	cmpl $1024, %ecx
	jb 1b
.endm

.global _start
.type _start, @function
_start:
	cli

	movl %ebx, bootstrap_mboot_info
	movl %eax, bootstrap_mboot_magic

	movl $bootstrap_stack_top, %esp

	# Clear the page directory
	movl $bootstrap_page_directory, %edi
	xorl %eax, %eax
	movl $1024, %ecx
1:	movl %eax, (%edi)
	addl $0x00000004, %edi
	decl %ecx
	jnz 1b

	# Identity map the low 16 MiB (includes VGA)
	build_pt bootstrap_pt0, 0, 0x00000000
	build_pt bootstrap_pt1, 0, 0x00400000
	build_pt bootstrap_pt2, 0, 0x00800000
	build_pt bootstrap_pt3, 0, 0x00C00000

	# Map the kernel image into the higher half on the VMA = phys + 0xC0000000
	build_pt bootstrap_pt4, 256, 0x00100000
	build_pt bootstrap_pt5, 0, 0x00400000
	build_pt bootstrap_pt6, 0, 0x00800000
	build_pt bootstrap_pt7, 0, 0x00C00000

	movl $bootstrap_page_directory, %edi
	movl $bootstrap_pt0, %eax
	orl $0x00000003, %eax
	movl %eax, 0*(4)(%edi)
	movl $bootstrap_pt1, %eax
	orl $0x00000003, %eax
	movl %eax, 1*(4)(%edi)
	movl $bootstrap_pt2, %eax
	orl $0x00000003, %eax
	movl %eax, 2*(4)(%edi)
	movl $bootstrap_pt3, %eax
	orl $0x00000003, %eax
	movl %eax, 3*(4)(%edi)
	movl $bootstrap_pt4, %eax
	orl $0x00000003, %eax
	movl %eax, 768*(4)(%edi)
	movl $bootstrap_pt5, %eax
	orl $0x00000003, %eax
	movl %eax, 769*(4)(%edi)
	movl $bootstrap_pt6, %eax
	orl $0x00000003, %eax
	movl %eax, 770*(4)(%edi)
	movl $bootstrap_pt7, %eax
	orl $0x00000003, %eax
	movl %eax, 771*(4)(%edi)

	# Give the directory etc. back to paging_init() (don't build a second)
	movl $bootstrap_page_directory, %eax
	movl %eax, bootstrap_page_directory_phys

	# Enable paging
	movl %eax, %cr3
	movl %cr0, %eax
	orl $0x80000000, %eax
	movl %eax, %cr0

	movl $bootstrap_pool_start, %eax
	movl %eax, bootstrap_pool_start_phys
	movl $bootstrap_pool_end, %eax
	movl %eax, bootstrap_pool_end_phys

	# Paging is on

	movl $stack_top, %esp

	call _init
	call kernel_main

	# Hang if kernel_main unexpectedly returns
	cli
1:	hlt
	jmp 1b
.size _start, . - _start

# Page directory and the tables it references
.balign 4096
bootstrap_page_directory:
	.skip 4096
bootstrap_pt0:
	.skip 4096
bootstrap_pt1:
	.skip 4096
bootstrap_pt2:
	.skip 4096
bootstrap_pt3:
	.skip 4096
bootstrap_pt4:
	.skip 4096
bootstrap_pt5:
	.skip 4096
bootstrap_pt6:
	.skip 4096
bootstrap_pt7:
	.skip 4096

# Stack for the bootstrap
.balign 16
bootstrap_stack_bottom:
	.skip 4096
bootstrap_stack_top:

# 1 GiB linear map
.balign 4096
bootstrap_pool_start:
	.skip 0x200000
bootstrap_pool_end:

# Values read back by paging_init()
.globl bootstrap_mboot_info
bootstrap_mboot_info:
	.long 0
.globl bootstrap_mboot_magic
bootstrap_mboot_magic:
	.long 0
.globl bootstrap_page_directory_phys
bootstrap_page_directory_phys:
	.long 0
.globl bootstrap_pool_start_phys
bootstrap_pool_start_phys:
	.long 0
.globl bootstrap_pool_end_phys
bootstrap_pool_end_phys:
	.long 0

# Reserve a stack for the kernel
# Only used after paging_init()
.section .bss
.align 16
stack_bottom:
.skip 16384  # 16 KiB
stack_top:
