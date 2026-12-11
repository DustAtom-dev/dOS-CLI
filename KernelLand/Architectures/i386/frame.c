/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: frame.c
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
#include <stddef.h>
#include <stdint.h>

#include <Kernel/memory.h>
#include <Kernel/paging.h>

#define NO_RUN UINT32_MAX

// Bitmap Allocator
// set = used
static uint32_t* bitmap;
static uint32_t frame_count;

static inline uint32_t frame_virt(uint32_t frame) {
	return KERNEL_VIRT_BASE + (frame * PAGE_SIZE);
}

static void bitmap_set(uint32_t frame) {
	bitmap[frame >> 5] |= (uint32_t)1 << (frame & 31);
}

static void bitmap_clear(uint32_t frame) {
	bitmap[frame >> 5] &= ~((uint32_t)1 << (frame & 31));
}

static bool bitmap_test(uint32_t frame) {
	return (bitmap[frame >> 5] & ((uint32_t)1 << (frame & 31))) != 0;
}

void frame_allocator_init(uint32_t bitmap_virt, uint32_t frames) {
	bitmap = (uint32_t*)(uintptr_t)bitmap_virt;
	frame_count = frames;

	// Everything is free, except the bits past the end of the last word
	for (uint32_t w = 0; w < (frames + 31) / 32; w++) {
		bitmap[w] = 0;
	}

	uint32_t padding = (frames % 32);
	if (padding != 0) {
		bitmap[(frames + 31) / 32 - 1] = 0xFFFFFFFFu << (32 - padding);
	}
}

void frame_mark_used(uint32_t frame) {
	bitmap_set(frame);
}

void frame_mark_free(uint32_t frame) {
	bitmap_clear(frame);
}

/*
 * Finds an array of `count` consecutive free frames and marks them used.
 * Returns UINT32_MAX when not found.
 */
static uint32_t alloc_contiguous(uint32_t count) {
	if (count == 0) {
		return NO_RUN;
	}

	const uint32_t words = (frame_count + 31) / 32;
	uint32_t run = 0;
	uint32_t run_start = 0;

	for (uint32_t w = 0; w < words; w++) {
		const uint32_t word = bitmap[w];

		for (uint32_t b = 0; b < 32; b++) {
			if (word & ((uint32_t)1 << b)) {
				run = 0;
				continue;
			}

			if (run == 0) {
				run_start = (w * 32) + b;
			}

			if (++run == count) {
				for (uint32_t i = 0; i < count; i++) {
					frame_mark_used(run_start + i);
				}
				return run_start;
			}
		}
	}

	return NO_RUN;  // failure
}

uint32_t frame_alloc(void) {
	const uint32_t frame = alloc_contiguous(1);
	if (frame == NO_RUN) {
		return 0;
	}

	return frame * PAGE_SIZE;
}

void frame_free(uint32_t phys) {
	frame_mark_free(phys / PAGE_SIZE);
}

size_t frame_allocator_free_frames(void) {
	size_t count = 0;
	for (uint32_t frame = 0; frame < frame_count; frame++) {
		if (!bitmap_test(frame)) {
			count++;
		}
	}

	return count;
}

void* kmalloc(size_t size) {
	if (size == 0) {
		size = 1;
	}

	const uint32_t pages = (uint32_t)((size + PAGE_SIZE - 1) / PAGE_SIZE);
	const uint32_t frame = alloc_contiguous(pages);
	if (frame == NO_RUN) {
		return NULL;
	}

	uint32_t* header = (uint32_t*)(uintptr_t)frame_virt(frame);
	*header = pages;

	return (void*)((uintptr_t)header + sizeof(uint32_t));
}

void kfree(void* ptr) {
	if (ptr == NULL) {
		return;
	}

	uint32_t* header = (uint32_t*)(uintptr_t)ptr - 1;
	const uint32_t pages = *header;
	const uint32_t first = ((uint32_t)(uintptr_t)header - KERNEL_VIRT_BASE) / PAGE_SIZE;

	for (uint32_t i = 0; i < pages; i++) {
		frame_mark_free(first + i);
	}
}
