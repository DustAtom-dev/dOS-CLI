/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: strncat.c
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

#include <string.h>

char* strncat(char* dest, const char* src, size_t n) {
	char* ret = dest;

	while (*dest != '\0') {
		dest++;
	}
	while (n > 0 && (*dest++ = *src++) != '\0') {
		n--;
	}

	*dest = '\0';
	return ret;
}
