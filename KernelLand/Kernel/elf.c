/*
	Program: dOS-CLI; Module: Kernel; File: elf.c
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

/*
 * A simple loader for static ELF32 executables.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <Kernel/addr_space.h>
#include <Kernel/elf.h>
#include <Kernel/memory.h>
#include <Kernel/paging.h>

/* Maps one page of a PT_LOAD segment. */
static bool map_segment_page(
	struct addr_space_t* space,
	const uint8_t* image,
	size_t image_size,
	const elf32_phdr_t* ph,
	uint32_t virt
) {
	const uint32_t frame = frame_alloc();
	if (frame == 0) {
		return false;
	}

	uint8_t* const page = (uint8_t*)paging_frame_virt(frame);
	memset(page, 0, PAGE_SIZE);

	/*
	 * `delta` is where this page starts relative to the segment's own vaddr,
	 * and is negative for the first page when p_vaddr is not page aligned.
	 * [lo, hi) is then the slice of the file that belongs on this page.
	 */
	const int64_t delta = (int64_t)(int32_t)virt - (int64_t)(int32_t)ph->vaddr;

	uint64_t lo = 0;
	uint64_t hi = 0;
	if (delta >= 0) {
		lo = (uint64_t)delta;
		hi = lo + PAGE_SIZE;
	} else {
		hi = (uint64_t)(-(int64_t)delta);
	}
	if (hi > ph->filesz) {
		hi = ph->filesz;
	}

	if (lo < hi) {
		const uint32_t src = (uint32_t)ph->offset + (uint32_t)lo;
		const uint32_t len = (uint32_t)(hi - lo);
		const uint32_t dst = delta < 0 ? (uint32_t)(-(int64_t)delta) : 0;

		if (src > image_size || len > image_size - src) {
			frame_free(frame);
			return false;
		}

		memcpy(page + dst, image + src, len);
	}

	const bool writable = (ph->flags & PF_W) != 0;
	if (!addr_space_map_user(space, virt, frame, writable ? PTE_WRITE : 0)) {
		frame_free(frame);
		return false;
	}

	return true;
}

/*
 * Loads `image` into `space` and returns its entry point, or -1 if the image
 * is not a loadable static ELF32 executable.
 */
int elf_load(struct addr_space_t* space, const void* image, size_t image_size) {
	if (image_size < sizeof(elf32_ehdr_t)) {
		return -1;
	}

	const uint8_t* const base = (const uint8_t*)image;
	const elf32_ehdr_t* const ehdr = (const elf32_ehdr_t*)image;

	if (
		ehdr->ident[0] != 0x7F
		|| ehdr->ident[1] != 'E'
		|| ehdr->ident[2] != 'L'
		|| ehdr->ident[3] != 'F'
		|| ehdr->ident[4] != ELFCLASS32
		|| ehdr->ident[5] != ELFDATA2LSB
		|| ehdr->ident[6] != 1  // ELF version
	) {
		return -1;
	}

	if (ehdr->type != ET_EXEC || ehdr->machine != EM_386) {
		return -1;
	}

	if (
		ehdr->phentsize != sizeof(elf32_phdr_t)
		|| ehdr->phnum == 0
		|| ehdr->phoff > image_size
	) {
		return -1;
	}

	const uint64_t table_size = (uint64_t)ehdr->phnum * sizeof(elf32_phdr_t);
	if (table_size > image_size - ehdr->phoff) {
		return -1;
	}

	for (uint16_t i = 0; i < ehdr->phnum; i++) {
		const elf32_phdr_t* const ph =
			(const elf32_phdr_t*)(base + ehdr->phoff + ((uint32_t)i * sizeof(elf32_phdr_t)));

		if (ph->type != PT_LOAD) {
			continue;
		}

		if (
			ph->offset > image_size
			|| ph->filesz > image_size - ph->offset
			|| ph->memsz < ph->filesz
		) {
			return -1;
		}

		const uint32_t virt_begin = PAGE_ALIGN_DOWN(ph->vaddr);
		const uint32_t virt_end = PAGE_ALIGN_UP(ph->vaddr + ph->memsz);

		for (uint32_t virt = virt_begin; virt < virt_end; virt += PAGE_SIZE) {
			if (!map_segment_page(space, base, image_size, ph, virt)) {
				return -1;
			}
		}
	}

	return (int)ehdr->entry;
}
