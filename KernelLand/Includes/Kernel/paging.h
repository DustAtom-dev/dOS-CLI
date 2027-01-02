/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: paging.h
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

#ifndef ARCH_X86_64_PAGING_H
#define ARCH_X86_64_PAGING_H

#include <stdbool.h>
#include <stdint.h>

#define PAGE_SIZE            4096

/* Must match KERNEL_VIRT_BASE in KernelLand/Architectures/x86_64/linker.ld. */
#define KERNEL_VIRT_BASE     0xFFFFFFFF80000000ULL
#define PHYS_MAP_BASE        0xFFFF800000000000ULL

#define LOW_IDENTITY_MAP_END 0x01000000
#define PHYS_MEM_FLOOR       (1u << 20)

/*
 * VMA = physical + KERNEL_VIRT_BASE wraps once physical passes 1 GiB, so the
 * linear map cannot describe more than this.
 * TODO: real address space manager.
 */
#define LINEAR_MAP_LIMIT (0x40000000u)

// Page table entry flags
#define PTE_PRESENT      ((uint32_t)1 << 0)
#define PTE_WRITE        ((uint32_t)1 << 1)
#define PTE_USER         ((uint32_t)1 << 2)
#define PTE_WRITETHROUGH ((uint32_t)1 << 3)
#define PTE_NOCACHE      ((uint32_t)1 << 4)
#define PTE_ACCESSED     ((uint32_t)1 << 5)
#define PTE_DIRTY        ((uint32_t)1 << 6)
#define PTE_HUGE         ((uint32_t)1 << 7)  // 4 MiB page; PDEs only
#define PTE_GLOBAL       ((uint32_t)1 << 8)
#define PTE_KERNEL       (PTE_PRESENT | PTE_WRITE)

#define PAGE_DIRECTORY_ENTRIES 1024
#define PAGE_TABLE_ENTRIES     1024

#define PD_INDEX(virt)     (((virt) >> 22) & 0x3FF)
#define PT_INDEX(virt)     (((virt) >> 12) & 0x3FF)
#define FRAME_OFFSET(virt) ((virt) & (PAGE_SIZE - 1))

#define PAGE_ALIGN_DOWN(x) ((x) & ~(uint32_t)(PAGE_SIZE - 1))
#define PAGE_ALIGN_UP(x)   (((x) + PAGE_SIZE - 1) & ~(uint32_t)(PAGE_SIZE - 1))

extern const uint32_t bootstrap_page_directory_phys;  // boot.S
extern const uint32_t bootstrap_pool_start_phys;      // boot.S
extern const uint32_t bootstrap_pool_end_phys;        // boot.S
extern const uint32_t bootstrap_mboot_info;           // boot.S
extern const uint32_t bootstrap_mboot_magic;          // boot.S

void paging_init(void);
void page_map(uint32_t virt, uint32_t phys, uint32_t flags);
bool page_map_in(uint32_t dir_phys, uint32_t virt, uint32_t phys, uint32_t flags);
uint32_t paging_read_cr0(void);
uint32_t paging_read_cr3(void);
uint32_t* paging_kernel_directory(void);
void* paging_frame_virt(uint32_t phys);

#endif
