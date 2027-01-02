/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: elf.h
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
 * Some of the ELF32 definitions.
 */

#ifndef _KERNEL_ELF_H
#define _KERNEL_ELF_H

#include <stddef.h>
#include <stdint.h>

#define ELF_MAGIC 0x464C457FU  // "\x7FELF" little-endian
#define ELFCLASS32 1
#define ELFDATA2LSB 1
#define ET_EXEC 2
#define EM_386 3
#define PT_NULL  0
#define PT_LOAD  1
#define PF_X 0x1
#define PF_W 0x2
#define PF_R 0x4

struct addr_space_t;

typedef struct __attribute__((packed)) elf32_ehdr_t {
	uint8_t  ident[16];
	uint16_t type;
	uint16_t machine;
	uint32_t version;
	uint32_t entry;
	uint32_t phoff;
	uint32_t shoff;
	uint32_t flags;
	uint16_t ehsize;
	uint16_t phentsize;
	uint16_t phnum;
	uint16_t shentsize;
	uint16_t shnum;
	uint16_t shstrndx;
} elf32_ehdr_t;

typedef struct __attribute__((packed)) elf32_phdr_t {
	uint32_t type;
	uint32_t offset;
	uint32_t vaddr;
	uint32_t paddr;
	uint32_t filesz;
	uint32_t memsz;
	uint32_t flags;
	uint32_t align;
} elf32_phdr_t;

/*
 * Loads a static ELF32 image into `space` and returns its entry point,
 * or -1 if the image is not a loadable static ELF32 executable.
 */
int elf_load(struct addr_space_t* space, const void* image, size_t image_size);

#endif
