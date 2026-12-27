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
#include <Kernel/pci.h>
#include <Kernel/time.h>
#include <Kernel/tty.h>
#include <Kernel/memory.h>

int sys_write(int fd, const void* buf, size_t len) {
	if (fd != 1) {
		errno = EBADF;
		return -1;
	}

	console_write((const char*)buf, len);
	return (int)len;
}

int sys_read(int fd, void* buf, size_t len) {
	if (fd != 0) {
		errno = EBADF;
		return -1;
	}
	if (len == 0) {
		return 0;
	}

	char* out = (char*)buf;
	const int saved_errno = errno;

	__asm__ volatile ("sti" ::: "memory");

	// Block until the first byte arrives
	out[0] = (char)console_getchar();

	__asm__ volatile ("cli" ::: "memory");

	size_t got = 1;
	while (got < len && console_kbhit()) {
		out[got++] = (char)console_getchar();
	}

	errno = saved_errno;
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

int sys_clear(void) {
	terminal_clear();
	return 0;
}

int sys_time(uint64_t* out_ns) {
	const struct addr_space_t* const space = addr_space_current();
	if (out_ns == NULL || !addr_space_check_user_buffer(space, out_ns, sizeof(*out_ns))) {
		// Kernel pointer or unmapped range
		errno = EINVAL;
		return -1;
	}

	*out_ns = time_uptime_ns();
	return 0;
}

int sys_sleep(uint32_t ms) {
	const int saved_errno = errno;

	__asm__ volatile ("sti" ::: "memory");
	time_sleep_ms(ms);
	__asm__ volatile ("cli" ::: "memory");

	errno = saved_errno;
	return 0;
}

/*
 * Copies the enumerated PCI functions into a user buffer.
 * Returns the (probably correct) number of devices.
 */
int sys_pci_scan(struct pci_device_t* out, size_t max) {
	const struct addr_space_t* const space = addr_space_current();

	if (
		out == NULL
		|| max == 0
		|| max > PCI_MAX_DEVICES
		|| !addr_space_check_user_buffer(space, out, max * sizeof(*out))
	) {
		errno = EINVAL;
		return -1;
	}

	const size_t total = pci_device_count();
	const size_t copy = total < max ? total : max;  // clamp

	for (size_t i = 0; i < copy; i++) {
		out[i] = *pci_device_at(i);
	}

	return (int)total;
}
