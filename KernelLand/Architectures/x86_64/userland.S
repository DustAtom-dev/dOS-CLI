/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: userland.S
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

/*
 * void user_mode_enter(
 *     uint32_t eip,
 *     uint32_t user_cs,
 *     uint32_t user_esp,
 *     uint32_t user_ss,
 *     uint32_t eflags
 * );
 */
.globl user_mode_enter
.type user_mode_enter, @function
user_mode_enter:
	movl 4(%esp), %eax   # eip
	movl 8(%esp), %ecx   # user_cs
	movl 12(%esp), %edx  # user_esp
	movl 16(%esp), %esi  # user_ss
	movl 20(%esp), %edi  # eflags

	/*
	 * Still ring 0 here, so loading a DPL 3 data segment is allowed, and the
	 * accesses that follow still work because CPL 0 may use any DPL.
	 */

	movw %si, %ds
	movw %si, %es
	movw %si, %fs
	movw %si, %gs

	pushl %esi  # SS
	pushl %edx  # ESP
	pushl %edi  # EFLAGS
	pushl %ecx  # CS
	pushl %eax  # EIP
	iret
.size user_mode_enter, . - user_mode_enter
