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
	bool negative = false;

	if (radix < 2 || radix > 16)
		return 0;

	unsigned long magnitude;
	if (!unsignd && value < 0) {
		negative = true;
		magnitude = (unsigned long)(-(value + 1)) + 1UL;
	} else {
		magnitude = (unsigned long)value;
	}

	// Build the string back to front
	do {
		const unsigned int digit = (unsigned int)(magnitude % radix);
		*(pbuffer++) = (char)(digit < 10 ? '0' + digit : (uppercase ? 'A' : 'a') + digit - 10);
		magnitude /= radix;
	} while (magnitude != 0);

	if (negative)
		*(pbuffer++) = '-';

	*pbuffer = '\0';

	// Reverse it
	const int len = pbuffer - buffer;
	for (int i = 0; i < len / 2; i++) {
		const char j = buffer[i];
		buffer[i] = buffer[len-i-1];
		buffer[len-i-1] = j;
	}

	return len;
}