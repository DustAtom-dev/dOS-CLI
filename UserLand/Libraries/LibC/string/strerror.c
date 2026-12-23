/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: strerror.c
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

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include <sys/errno.h>

static const char* const strerror_table[] = {
	"No error information",       // impossible
	"Bad file descriptor",        // EBADF
	"Invalid argument",           // EINVAL
	"Input/Output error",         // EIO
	"Out of memory",              // ENOMEM
	"Unimplemented system call",  // ENOSYS
	"Value overflow",             // EOVERFLOW
};

#define STRERROR_TABLE_SIZE \
	(sizeof(strerror_table) / sizeof(strerror_table[0]))

const char* strerror(int error) {
	if (error > 0 && (size_t)error < STRERROR_TABLE_SIZE) {
		return strerror_table[error];
	}

	// Not in the table
	// Fallback
	static char unknown[32];
	strcpy(unknown, "Unknown error ");

	itoa((long)error, 10, false, false, unknown + strlen(unknown));

	return unknown;
}
