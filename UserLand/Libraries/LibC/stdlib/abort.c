/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: abort.c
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

#include <stdio.h>
#include <stdlib.h>

#if defined(__is_libk)
#include <Kernel/panic.h>
#endif

__attribute__((__noreturn__)) void abort(void) {
#if defined(__is_libk)
	panic("abort()");
#else
	// TODO: Abnormally terminate the process as if by SIGABRT
	printf("abort()\n");
#endif

	for (;;);
	__builtin_unreachable();
}
