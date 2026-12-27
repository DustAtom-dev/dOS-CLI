/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: syscall.c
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
 * The userland half of the system call interface.
 */

#include <stddef.h>
#include <stdint.h>

#include <sys/syscall.h>

int syscall(int number, int a, int b, int c, int d, int e) {
	int result;

	__asm__ volatile (
		"int $0x80"
		: "=a"(result)
		: "0"(number), "b"(a), "c"(b), "d"(c), "S"(d), "D"(e)
		: "memory", "cc"
	);

	if (result < 0) {
		errno = -result;
		return -1;
	}

	return result;
}

__attribute__((__noreturn__)) void sys_exit(int code) {
	syscall(SYS_EXIT, code, 0, 0, 0, 0);
	__builtin_unreachable();
}

int sys_read(int fd, void* buf, size_t len) {
	return syscall(SYS_READ, fd, (int)(uintptr_t)buf, (int)len, 0, 0);
}

int sys_write(int fd, const void* buf, size_t len) {
	return syscall(SYS_WRITE, fd, (int)(uintptr_t)buf, (int)len, 0, 0);
}

int sys_meminfo(void) {
	return syscall(SYS_MEMINFO, 0, 0, 0, 0, 0);
}

int sys_clear(void) {
	return syscall(SYS_CLEAR, 0, 0, 0, 0, 0);
}

int sys_time(uint64_t* out_ns) {
	return syscall(SYS_TIME, (int)(uintptr_t)out_ns, 0, 0, 0, 0);
}

int sys_sleep(uint32_t ms) {
	return syscall(SYS_SLEEP, (int)ms, 0, 0, 0, 0);
}

int sys_pci_scan(struct pci_device_t* out, size_t max) {
	return syscall(SYS_PCI_SCAN, (int)(uintptr_t)out, (int)max, 0, 0, 0);
}
