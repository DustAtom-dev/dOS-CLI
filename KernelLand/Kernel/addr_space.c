/*
	Program: dOS-CLI; Module: Kernel; File: addr_space.c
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

#include <Kernel/addr_space.h>
#include <Kernel/memory.h>
#include <Kernel/paging.h>

#define PD_BITS  PAGE_DIRECTORY_ENTRIES
#define PD_WORDS (PD_BITS / (sizeof(uint32_t) * 8))

struct addr_space_t {
	uint32_t dir_phys;
	uint32_t* dir;  // kernel-mapped view of the directory

	uint32_t shared[PD_WORDS];

	uint32_t user_low;   // lowest user VMA mapped so far
	uint32_t user_high;  // highest + 1
};

static struct addr_space_t* current_space;

static void mark_shared(struct addr_space_t* space, uint32_t index) {
	space->shared[index >> 5] |= (uint32_t)1 << (index & 31);
}

static bool is_shared(struct addr_space_t* space, uint32_t index) {
	return (space->shared[index >> 5] & ((uint32_t)1 << (index & 31))) != 0;
}

static void clear_shared(struct addr_space_t* space, uint32_t index) {
	space->shared[index >> 5] &= ~((uint32_t)1 << (index & 31));
}

static void extend_user_range(struct addr_space_t* space, uint32_t low, uint32_t high) {
	if (space->user_low == 0 || low < space->user_low) {
		space->user_low = low;
	}
	if (high > space->user_high) {
		space->user_high = high;
	}
}

struct addr_space_t* addr_space_create(void) {
	struct addr_space_t* space = (struct addr_space_t*)kmalloc(sizeof(*space));
	if (space == NULL) {
		return NULL;
	}

	const uint32_t dir_phys = frame_alloc();
	if (dir_phys == 0) {
		kfree(space);
		return NULL;
	}

	space->dir_phys = dir_phys;
	space->dir = (uint32_t*)paging_frame_virt(dir_phys);
	space->user_low = 0;
	space->user_high = 0;
	for (size_t w = 0; w < PD_WORDS; w++) {
		space->shared[w] = 0;
	}

	/*
	 * Copy the kernel's directory so the higher-half linear map, the identity
	 * map and the kernel image all stay reachable.
	 */
	const uint32_t* const kernel_dir = paging_kernel_directory();
	for (uint32_t i = 0; i < PD_BITS; i++) {
		space->dir[i] = kernel_dir[i];
		if (kernel_dir[i] & PTE_PRESENT) {
			mark_shared(space, i);
		}
	}

	return space;
}

void addr_space_destroy(struct addr_space_t* space) {
	if (space == NULL) {
		return;
	}

	for (uint32_t i = 0; i < PD_BITS; i++) {
		const uint32_t entry = space->dir[i];
		if (!(entry & PTE_PRESENT)) {
			continue;
		}
		if (is_shared(space, i)) {
			// Kernel's page table
			continue;
		}

		const uint32_t table_phys = entry & ~0xFFFu;
		uint32_t* const table = (uint32_t*)paging_frame_virt(table_phys);
		for (uint32_t j = 0; j < PAGE_TABLE_ENTRIES; j++) {
			table[j] = 0;
		}
		frame_free(table_phys);
	}

	frame_free(space->dir_phys);
	kfree(space);
}

void addr_space_switch(struct addr_space_t* space) {
	current_space = space;
	__asm__ volatile ("mov %0, %%cr3" :: "r"(space->dir_phys) : "memory");
}

struct addr_space_t* addr_space_current(void) {
	return current_space;
}

bool addr_space_map_user(struct addr_space_t* space, uint32_t virt, uint32_t phys, uint32_t flags) {
	const uint32_t index = PD_INDEX(virt);
	if (is_shared(space, index)) {
		// Do not write user pages into a page table the kernel is using
		return false;
	}

	const uint32_t low = PAGE_ALIGN_DOWN(virt);
	const uint32_t high = PAGE_ALIGN_UP(virt + PAGE_SIZE);

	if (!page_map_in(space->dir_phys, low, phys, flags | PTE_USER)) {
		return false;
	}

	clear_shared(space, index);
	extend_user_range(space, low, high);
	return true;
}

uint32_t addr_space_map_stack(struct addr_space_t* space, size_t pages) {
	if (pages == 0) {
		return 0;
	}

	uint32_t virt = USER_STACK_BASE;
	for (size_t i = 0; i < pages; i++) {
		const uint32_t frame = frame_alloc();
		if (frame == 0) {
			return 0;
		}

		uint32_t* const page = (uint32_t*)paging_frame_virt(frame);
		for (size_t w = 0; w < PAGE_SIZE / sizeof(uint32_t); w++) {
			page[w] = 0;
		}

		if (!addr_space_map_user(space, virt, frame, PTE_WRITE)) {
			return 0;
		}
		virt += PAGE_SIZE;
	}

	return virt;
}

bool addr_space_check_user_buffer(const struct addr_space_t* space, const void* ptr, size_t len) {
	if (space == NULL) {
		return true;
	}
	if (len == 0) {
		return true;
	}

	const uintptr_t begin = (uintptr_t)ptr;
	const uintptr_t end = begin + len;

	if (end < begin) {
		return false;
	}

	return begin >= space->user_low && end <= space->user_high;
}
