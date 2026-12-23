/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: sys/errno.h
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

#ifndef _SYS_ERRNO_H
#define _SYS_ERRNO_H 1

#define EBADF     (1)  // bad file descriptor
#define EINVAL    (2)  // invalid argument
#define EIO       (3)  // I/O error
#define ENOMEM    (4)  // out of memory
#define ENOSYS    (5)  // unimplemented system call
#define EOVERFLOW (6)  // result does not fit in the destination

extern int errno;

#endif
