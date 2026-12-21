/*
	Program: dOS-CLI; Module: Kernel; File: syscall.c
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

/*
 * The kernel half of the system call interface.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

#include <sys/syscall.h>

#include <Kernel/addr_space.h>
#include <Kernel/console.h>
#include <Kernel/time.h>
#include <Kernel/tty.h>
#include <Kernel/memory.h>

int sys_write(int fd, const void* buf, size_t len) {
	if (fd != 1) {
		return EBADF;
	}

	console_write((const char*)buf, len);
	return (int)len;
}

int sys_read(int fd, void* buf, size_t len) {
	if (fd != 0) {
		return EBADF;
	}
	if (len == 0) {
		return 0;
	}

	char* out = (char*)buf;

	__asm__ volatile ("sti" ::: "memory");

	// Block until the first byte arrives
	out[0] = (char)console_getchar();

	__asm__ volatile ("cli" ::: "memory");

	size_t got = 1;
	while (got < len && console_kbhit()) {
		out[got++] = (char)console_getchar();
	}

	return (int)got;
}

__attribute__((__noreturn__)) void sys_exit(int code) {
	// TODO: in userland, it kills the process
	// TODO: do something useful with the code

	char num[16];
	itoa((long)code, 10, false, true, num);

	console_writestring("kernel: process exiting (code ");
	console_writestring(num);
	console_writestring(")\n");

	halt();
	__builtin_unreachable();
}

int sys_meminfo(void) {
	return (int)frame_allocator_free_frames();
}

void sys_clear(void) {
	terminal_clear();
}

int sys_time(uint64_t* out_ns) {
	const struct addr_space_t* const space = addr_space_current();
	if (out_ns == NULL || !addr_space_check_user_buffer(space, out_ns, sizeof(*out_ns))) {
		// Kernel pointer or unmapped range
		return EINVAL;
	}

	*out_ns = time_uptime_ns();
	return 0;
}

void sys_sleep(uint32_t ms) {
	__asm__ volatile ("sti" ::: "memory");
	time_sleep_ms(ms);
	__asm__ volatile ("cli" ::: "memory");
}
