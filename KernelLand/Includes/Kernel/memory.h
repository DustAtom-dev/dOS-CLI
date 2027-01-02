/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: memory.h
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

#ifndef ARCH_X86_64_MEMORY_H
#define ARCH_X86_64_MEMORY_H

#include <stdint.h>
#include <stddef.h>

void frame_allocator_init(uint32_t bitmap, uint32_t frame_count);
void frame_mark_used(uint32_t frame);
void frame_mark_free(uint32_t frame);
uint32_t frame_alloc(void);
void frame_free(uint32_t phys);
size_t frame_allocator_free_frames(void);
void* kmalloc(size_t size);
void kfree(void* ptr);

#endif
