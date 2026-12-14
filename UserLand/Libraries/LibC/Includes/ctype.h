/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: ctype.h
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

#ifndef _CTYPE_H
#define _CTYPE_H 1

#include <sys/cdefs.h>

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

int isupper(int);
int islower(int);
int toupper(int);
int tolower(int);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // _CTYPE_H
