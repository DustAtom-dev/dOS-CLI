/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: paging.c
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
#include <stdint.h>
#include <stdio.h>

#include <Kernel/memory.h>
#include <Kernel/paging.h>
#include <Kernel/panic.h>

#include "multiboot2.h"

#define MAX_MEMORY_MAP_REGIONS 64

extern char __kernel_phys_start[];  // linker.ld
extern char __kernel_phys_end[];    // linker.ld

static uint32_t pool_cursor;

/*
 * Bump-allocates `pages` contiguous pages from the bootstrap pool.
 * Returns the start of the pages.
 */
static uint32_t pool_alloc(uint32_t pages) {
	const uint32_t start = pool_cursor;
	pool_cursor += pages * PAGE_SIZE;
	if (pool_cursor > bootstrap_pool_end_phys) {
		panic("bootstrap page table pool exhausted");
	}
	return start;
}

/*
 * Only for frames the identity map is guaranteed to cover (see
 * `LOW_IDENTITY_MAP_END`): the bootstrap page directory and the bootstrap pool
 * below it.
 * Anything from `frame_alloc()` goes through `paging_frame_virt()`instead.
 */
static inline uint32_t* phys_ptr(uint32_t phys) {
	return (uint32_t*)(uintptr_t)phys;
}

// TODO: abstract (for interrupt_handler too)
uint32_t paging_read_cr0(void) {
	uint32_t value;
	__asm__ volatile ("mov %%cr0, %0" : "=r"(value));
	return value;
}

// TODO: abstract (for interrupt_handler too)
uint32_t paging_read_cr3(void) {
	uint32_t value;
	__asm__ volatile ("mov %%cr3, %0" : "=r"(value));
	return value;
}

void* paging_frame_virt(uint32_t phys) {
	return (void*)(uintptr_t)(KERNEL_VIRT_BASE + phys);
}

uint32_t* paging_kernel_directory(void) {
	return paging_frame_virt(bootstrap_page_directory_phys);
}

/*
 * Don't rearrange to `const uint32_t* directory`, please!
 * In C, the `const` keyword applies to whatever *precedes* it,
 * or immediately follows it if nothing precedes it.
 *
 * That means that:
 * - `uint32_t* const a` is a constant pointer to mutable uint32_t.
 * - `const uint32_t* a` is a pointer to constant uint32_t. Meaning
 * the value at the target address cannot be modified through `a`,
 * but `a` itself can be reassigned to point to another uint32_t.
 */

/* Bootstrap mapping. Page tables come from the reserved pool. */
static void page_map_bootstrap(uint32_t virt, uint32_t phys, uint32_t flags) {
	uint32_t* const directory = phys_ptr(bootstrap_page_directory_phys);
	const uint32_t entry = directory[PD_INDEX(virt)];

	uint32_t table_phys;
	if (entry & PTE_PRESENT) {
		table_phys = entry & ~0xFFFu;
	} else {
		table_phys = pool_alloc(1);
		uint32_t* const table = phys_ptr(table_phys);
		for (uint32_t i = 0; i < PAGE_TABLE_ENTRIES; i++) {
			table[i] = 0;
		}
		directory[PD_INDEX(virt)] = table_phys | PTE_KERNEL;
	}

	phys_ptr(table_phys)[PT_INDEX(virt)] = (phys & ~0xFFFu) | (flags & 0xFFFu);
}

void page_map(uint32_t virt, uint32_t phys, uint32_t flags) {
	page_map_bootstrap(virt, phys, flags);
}

/*
 * Maps `virt` into an arbitrary page directory. Page tables that have to be
 * created come from the frame allocator.
 *
 * Returns false if a page table could not be allocated.
 */
bool page_map_in(uint32_t dir_phys, uint32_t virt, uint32_t phys, uint32_t flags) {
	uint32_t* const directory = (uint32_t*)paging_frame_virt(dir_phys);
	const uint32_t pde_index = PD_INDEX(virt);
	const uint32_t user = flags & PTE_USER;

	uint32_t entry = directory[pde_index];
	uint32_t table_phys;
	uint32_t* table;

	if (entry & PTE_PRESENT) {
		table_phys = entry & ~0xFFFu;
		table = (uint32_t*)paging_frame_virt(table_phys);
		if (user) {
			directory[pde_index] = table_phys | PTE_KERNEL | PTE_USER;
		}

	} else {
		const uint32_t frame = frame_alloc();
		if (frame == 0) {
			return false;
		}

		table_phys = frame;
		table = (uint32_t*)paging_frame_virt(table_phys);
		for (uint32_t i = 0; i < PAGE_TABLE_ENTRIES; i++) {
			table[i] = 0;
		}
		directory[pde_index] = table_phys | PTE_KERNEL | user;
	}

	table[PT_INDEX(virt)] = (phys & ~0xFFFu) | ((flags | PTE_PRESENT) & 0xFFFu);
	return true;
}

// Marks every frame in [base, base + length) as in use
static void reserve_range(uint32_t base, uint32_t length) {
	const uint32_t first = base / PAGE_SIZE;
	const uint32_t count = (length + PAGE_SIZE - 1) / PAGE_SIZE;

	for (uint32_t i = 0; i < count; i++) {
		frame_mark_used(first + i);
	}
}

/*
 * Traverses the Multiboot 2 memory map tag, collecting the regions the bootloader
 * reports as available RAM.
 * Returns `true` upon success.
 * If the map could not be read, `false` is returned instead.
 */
static bool parse_memory_map(uint32_t* base, uint32_t* length, uint32_t* count) {
	const mb2_info_t* const info = (const mb2_info_t*)(uintptr_t)bootstrap_mboot_info;

	if ((uint32_t)(uintptr_t)info >= LOW_IDENTITY_MAP_END) {
		// Out of range
		return false;
	}

	const mb2_tag_t* const tag = mb2_find_tag(info, MB2_TAG_MEMORY_MAP);
	if (tag == NULL) {
		// Bad tag
		return false;
	}

	const mb2_mmap_tag_t* const mmap = (const mb2_mmap_tag_t*)(uintptr_t)tag;
	if (
		mmap->tag.size < sizeof(mb2_mmap_tag_t)
		|| mmap->entry_size < sizeof(mb2_mmap_entry_t)
	) {
		// Bad sizes
		return false;
	}

	const uint32_t mmap_phys = (uint32_t)(uintptr_t)mmap;
	const uint32_t entries = (
		(mmap->tag.size - sizeof(mb2_mmap_tag_t)) / mmap->entry_size
	);

	for (uint32_t i = 0; i < entries; i++) {
		const mb2_mmap_entry_t* const entry = (
			(const mb2_mmap_entry_t*)(uintptr_t)(
				mmap_phys + sizeof(mb2_mmap_tag_t) + i * mmap->entry_size
			)
		);

		// TODO: Once the kernel is 64-bit, change this
		const bool usable = (
			entry->type == MB2_MEMORY_AVAILABLE
			&& entry->addr <= 0xFFFFFFFFu  // 32-bit
			&& entry->len <= 0xFFFFFFFFu   // 32-bit
		);

		if (usable && *count < MAX_MEMORY_MAP_REGIONS) {
			base[*count] = (uint32_t)entry->addr;
			length[*count] = (uint32_t)entry->len;
			(*count)++;
		}
	}

	return *count > 0;
}

void paging_init(void) {
	if (bootstrap_mboot_magic != MB2_MAGIC) {
		panic("not loaded by a Multiboot 2 bootloader");
	}

	pool_cursor = bootstrap_pool_start_phys;

	const mb2_info_t* const info = (
		(const mb2_info_t*)(uintptr_t)bootstrap_mboot_info
	);

	uint32_t base[MAX_MEMORY_MAP_REGIONS];
	uint32_t length[MAX_MEMORY_MAP_REGIONS];
	uint32_t count = 0;

	uint32_t top_of_ram;
	if (parse_memory_map(base, length, &count)) {
		top_of_ram = 0;
		for (uint32_t i = 0; i < count; i++) {
			const uint32_t end = base[i] + length[i];

			if (end > top_of_ram) {
				top_of_ram = end;
			}
		}
	
	} else {
		// Fall back to what the bootloader said about conventional memory
		const mb2_tag_t* const basic = mb2_find_tag(info, MB2_TAG_BASIC_MEMINFO);
		if (basic == NULL) {
			panic("neither a memory map nor basic memory information");
		}

		const mb2_basic_meminfo_tag_t* const mem = (
			(const mb2_basic_meminfo_tag_t*)(uintptr_t)basic
		);

		base[0] = 0;
		length[0] = (mem->mem_upper * 1024) + (1u << 20);
		count = 1;
		top_of_ram = length[0];
	}

	if (top_of_ram == 0) {
		panic("no usable memory reported");
	}
	if (top_of_ram > LINEAR_MAP_LIMIT) {
		printf(
			"paging: %u MiB of RAM, capping the linear map at %u MiB\n",
			(top_of_ram >> 20),
			(LINEAR_MAP_LIMIT >> 20)
		);
		top_of_ram = LINEAR_MAP_LIMIT;
	}

	const uint32_t frame_count = (top_of_ram + PAGE_SIZE - 1) / PAGE_SIZE;

	const uint32_t bitmap_frames = (
		(
			(frame_count + 31) / 32 * sizeof(uint32_t) + PAGE_SIZE - 1
		) / PAGE_SIZE
	);
	const uint32_t bitmap_phys = pool_alloc(bitmap_frames);

	frame_allocator_init(bitmap_phys, frame_count);

	const uint32_t image_start = (uint32_t)(uintptr_t)__kernel_phys_start;
	const uint32_t image_end = (uint32_t)(uintptr_t)__kernel_phys_end;

	reserve_range(0, PHYS_MEM_FLOOR);
	reserve_range(image_start, image_end - image_start);
	reserve_range(bootstrap_mboot_info, info->total_size);

	// Reserve the Multiboot 2 module images
	for (
		const mb2_tag_t* tag = mb2_tag_first(info);
		tag != NULL;
		tag = mb2_tag_next(info, tag)
	) {
		if (tag->type != MB2_TAG_MODULE) {
			continue;
		}

		const mb2_module_tag_t* const mod = (const mb2_module_tag_t*)(uintptr_t)tag;
		if (mod->mod_end <= mod->mod_start || mod->mod_end > LINEAR_MAP_LIMIT) {
			continue;
		}
		reserve_range(mod->mod_start, mod->mod_end - mod->mod_start);
	}

	/*
	 * Map every usable region into the higher half.
	 * Bootstrap already mapped the kernel image on the same
	 * VMA = phys + KERNEL_VIRT_BASE convention, so we are overwriting with
	 * identical entries.
	 */
	for (uint32_t i = 0; i < count; i++) {
		if (base[i] >= LINEAR_MAP_LIMIT) {
			continue;
		}

		uint32_t phys = base[i] < PHYS_MEM_FLOOR ? PHYS_MEM_FLOOR : base[i];
		
		// Clip the region to the limit
		const uint32_t end = (
			base[i] + length[i] > LINEAR_MAP_LIMIT
			? LINEAR_MAP_LIMIT
			: base[i] + length[i]
		);

		for (phys = PAGE_ALIGN_DOWN(phys); phys < end; phys += PAGE_SIZE) {
			page_map(KERNEL_VIRT_BASE + phys, phys, PTE_KERNEL);
		}
	}

	// Ask for write-back caches
	uint32_t cr0 = paging_read_cr0();
	cr0 &= ~((uint32_t)1 << 30);  // CD
	cr0 &= ~((uint32_t)1 << 29);  // NW
	cr0 |= (uint32_t)1 << 31;     // PG (redundant)
	__asm__ volatile ("mov %0, %%cr0" :: "r"(cr0) : "memory");

	printf(
		"paging: %u MiB usable RAM across %u region(s), %u free frame(s)\n",
		(top_of_ram >> 20),
		count,
		(uint32_t)frame_allocator_free_frames()
	);
	printf("paging: CR0 = 0x%X, CR3 = 0x%X\n", paging_read_cr0(), paging_read_cr3());
}
