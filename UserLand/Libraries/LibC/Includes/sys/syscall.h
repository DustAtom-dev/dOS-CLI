/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: syscall.h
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

#ifndef _SYS_SYSCALL_H
#define _SYS_SYSCALL_H 1

#include <stddef.h>
#include <stdint.h>

#include <sys/errno.h>
#include <sys/pci.h>

#define SYS_EXIT     1
#define SYS_READ     2
#define SYS_WRITE    3
#define SYS_MEMINFO  4
#define SYS_CLEAR    5
#define SYS_TIME     6
#define SYS_SLEEP    7
#define SYS_PCI_SCAN 8

int syscall(int number, int a, int b, int c, int d, int e);

__attribute__((__noreturn__)) void sys_exit(int code);
int sys_read(int fd, void* buf, size_t len);
int sys_write(int fd, const void* buf, size_t len);
int sys_meminfo(void);
int sys_clear(void);
int sys_time(uint64_t* out_ns);
int sys_sleep(uint32_t ms);
int sys_pci_scan(struct pci_device_t* out, size_t max);

#endif
