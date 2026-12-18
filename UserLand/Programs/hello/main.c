/*
	Program: dOS-CLI; Module: Userland; Program: hello; File: main.c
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
#include <stdio.h>

#include <sys/syscall.h>

#define KERNEL_ADDR_TEST 0xC0100000

// Inside boot.S
#define IDENTITY_ADDR_TEST 0x1000

__attribute__((__noreturn__)) void _start(void) {
	puts("hello from ring 3");

	const int should_be_refused = sys_write(1, (const void*)(uintptr_t)KERNEL_ADDR_TEST, 4);
	
	printf("write to a kernel pointer returned %d, expected %d\n", should_be_refused, (int)EINVAL);
	printf("free frames: %d\n", sys_meminfo());
	puts("now page faulting");

	volatile const uint32_t* const segfault = (volatile const uint32_t*)(uintptr_t)IDENTITY_ADDR_TEST;
	printf("reading 0x%X gave 0x%X\n", (unsigned)IDENTITY_ADDR_TEST, *segfault);

	sys_exit(0);
	__builtin_unreachable();
}
