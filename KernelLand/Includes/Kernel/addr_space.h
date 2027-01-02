/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: addr_space.h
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

#ifndef _KERNEL_ADDR_SPACE_H
#define _KERNEL_ADDR_SPACE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define USER_PROGRAM_BASE 0x08048000
#define USER_STACK_BASE   0x04000000
#define USER_STACK_PAGES  2

struct addr_space_t;

struct addr_space_t* addr_space_create(void);
void addr_space_destroy(struct addr_space_t* space);
void addr_space_switch(struct addr_space_t* space);
struct addr_space_t* addr_space_current(void);

bool addr_space_map_user(struct addr_space_t* space, uint32_t virt, uint32_t phys, uint32_t flags);
uint32_t addr_space_map_stack(struct addr_space_t* space, size_t pages);
bool addr_space_check_user_buffer(const struct addr_space_t* space, const void* ptr, size_t len);

#endif
