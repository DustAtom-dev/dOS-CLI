/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: multiboot2.h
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

#ifndef ARCH_X86_64_MULTIBOOT2_H
#define ARCH_X86_64_MULTIBOOT2_H

#include <stdint.h>

#define MB2_MAGIC 0x36D76289  // passed in EAX

/* Tag types for the kernel. */
#define MB2_TAG_END 0
#define MB2_TAG_MODULE 3
#define MB2_TAG_BASIC_MEMINFO 4
#define MB2_TAG_MEMORY_MAP 6
#define MB2_TAG_FRAMEBUFFER 8

/* Type values for a memory map entry. */
#define MB2_MEMORY_AVAILABLE 1
#define MB2_MEMORY_RESERVED 2
#define MB2_MEMORY_ACPI_RECLAIMABLE 3
#define MB2_MEMORY_NVS 4
#define MB2_MEMORY_BADRAM 5

typedef struct __attribute__((packed)) mb2_info_t {
	uint32_t
	total_size,  // total size in bytes, including everything
	reserved;    // zero
} mb2_info_t;

// Header for every tag
typedef struct __attribute__((packed)) mb2_tag_t {
	uint32_t
	type,
	size;
} mb2_tag_t;

// One region of the memory map
typedef struct __attribute__((packed)) mb2_mmap_entry_t {
	uint64_t
	addr,      // base physical address
	len;       // length in bytes
	uint32_t
	type,
	reserved;  // zero
} mb2_mmap_entry_t;

// MB2_TAG_MEMORY_MAP
typedef struct __attribute__((packed)) mb2_mmap_tag_t {
	mb2_tag_t tag;
	uint32_t
	entry_size,     // size of one entry, multiple of 8
	entry_version;  // 0
} mb2_mmap_tag_t;

// MB2_TAG_MODULE
typedef struct __attribute__((packed)) mb2_module_tag_t {
	mb2_tag_t tag;
	uint32_t
	mod_start,  // physical address of the module image
	mod_end;    // one after the last byte
} mb2_module_tag_t;

// MB2_TAG_BASIC_MEMINFO
typedef struct __attribute__((packed)) mb2_basic_meminfo_tag_t {
	mb2_tag_t tag;
	uint32_t
	mem_lower,  // KiB of usable memory below 1 MiB
	mem_upper;  // KiB of usable memory in range [1 MiB, 16 MiB]
} mb2_basic_meminfo_tag_t;

/* Rounds a byte count up to the 8-byte alignment. */
static inline uint32_t mb2_align_up8(uint32_t value) {
	return (value + 7) & ~7u;
}

/*
 * Returns a pointer to the first tag (`const mb2_tag_t*`).
 * If the structure is malformed or too small, `NULL` is returned instead.
 */
static inline const mb2_tag_t* mb2_tag_first(const mb2_info_t* info) {
	const uint32_t base = (uint32_t)(uintptr_t)info;
	const uint32_t end = base + info->total_size;

	// Must cover at least the fixed header and one end tag
	if (
		info->total_size < sizeof(mb2_info_t) + sizeof(mb2_tag_t)  // bad size
		|| end < base                                              // wrapped around
	) {
		return NULL;
	}
	return (const mb2_tag_t*)(uintptr_t)(base + sizeof(mb2_info_t));
}

/*
 * Returns the tag after `tag`.
 * If we are at the end of the structure or an end tag is passed, NULL is returned instead.
 */
static inline const mb2_tag_t* mb2_tag_next(const mb2_info_t* info, const mb2_tag_t* tag) {
	const uint32_t base = (uint32_t)(uintptr_t)info;
	const uint32_t end = base + info->total_size;
	const uint32_t addr = (uint32_t)(uintptr_t)tag;

	if (
		end < base                        // wrapped around
		|| tag->type == MB2_TAG_END       // end of the list
		|| tag->size < sizeof(mb2_tag_t)  // bad size
		|| tag->size > end - addr         // bad size
	) {
		return NULL;
	}

	const uint32_t next = mb2_align_up8(addr + tag->size);

	if (next + sizeof(mb2_tag_t) > end) {
		// Bad size
		return NULL;
	}
	return (const mb2_tag_t*)(uintptr_t)next;
}

/*
 * Returns the first tag of `type`.
 * If a tag of type `type` cannot be found, NULL is returned instead.
 */
static inline const mb2_tag_t* mb2_find_tag(const mb2_info_t* info, uint32_t type) {
	for (
		const mb2_tag_t* tag = mb2_tag_first(info);
		tag != NULL;
		tag = mb2_tag_next(info, tag)
	) {
		if (tag->type == type) {
			return tag;
		}
	}
	return NULL;  // absent or malformed
}

#endif
