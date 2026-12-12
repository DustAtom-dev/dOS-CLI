/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: atoa.c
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

#include <stdbool.h>

int itoa(long value, unsigned int radix, bool uppercase, bool unsignd, char* buffer) {
	char* pbuffer = buffer;
	int	negative = 0;
	int	i, len;

	if (radix > 16)
		return 0;

	if (value < 0 && !unsignd) {
		negative = 1;
		value = -value;
	}

	// Build the string back to front
	do {
		int digit = (int)(value % (long)radix);
		*(pbuffer++) = (char)(digit < 10 ? '0' + digit : (uppercase ? 'A' : 'a') + digit - 10);
		value /= (long)radix;
	} while (value > 0);

	if (negative)
		*(pbuffer++) = '-';

	*pbuffer = '\0';

	// Reverse it
	len = pbuffer - buffer;
	for (i = 0; i < len / 2; i++) {
		char j = buffer[i];
		buffer[i] = buffer[len-i-1];
		buffer[len-i-1] = j;
	}

	return len;
}