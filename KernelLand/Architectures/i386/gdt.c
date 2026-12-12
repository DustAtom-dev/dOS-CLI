/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: gdt.c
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

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#include <Kernel/gdt.h>

#define DESCRIPTOR_SIZE_BYTES 8
#define DESCRIPTOR_COUNT 6
#define DESCRIPTORS_ARRAY_SIZE (DESCRIPTOR_SIZE_BYTES * DESCRIPTOR_COUNT)

static struct tss_t tss;
static uint8_t kernel_stack[4096] __attribute__((aligned(16)));

static void _encode_entry(uint8_t* target, struct gdt_descriptor_t source) {
	// Check the limit to make sure that it can be encoded
	if (source.limit > 0xFFFFF) {
		perror("GDT cannot encode limits larger than 0xFFFFF");
		abort();
	}
	
	// Encode the limit
	target[0] = source.limit & 0xFF;
	target[1] = (source.limit >> 8) & 0xFF;
	target[6] = (source.limit >> 16) & 0x0F;

	// Encode the base
	target[2] = source.base & 0xFF;
	target[3] = (source.base >> 8) & 0xFF;
	target[4] = (source.base >> 16) & 0xFF;
	target[7] = (uint8_t)((source.base >> 24) & 0xFF);

	// Encode the access byte
	target[5] = source.access_byte;

	// Encode the flags
	target[6] |= (source.flags << 4);
}

// Must be called before gdt_init!
void tss_init(void) {
    tss.ss0 = 0x10;  // kernel data selector
    tss.esp0 = (uint32_t)(uintptr_t)(kernel_stack + sizeof(kernel_stack));
    tss.iomap_base = sizeof(tss);  // no I/O bitmap
}

uint8_t descriptors[DESCRIPTORS_ARRAY_SIZE];
void gdt_init(void) {
	struct gdt_descriptor_t null = {  // Null Descriptor
		.base = 0,
		.limit = 0,
		.access_byte = 0,
		.flags = 0
	};
	struct gdt_descriptor_t kernel_code = {  // Kernel Mode Code Segment
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = 0x9A,
		.flags = 0xC
	};
	struct gdt_descriptor_t kernel_data = {  // Kernel Mode Data Segment
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = 0x92,
		.flags = 0xC
	};
	struct gdt_descriptor_t user_code = {  // User Mode Code Segment
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = 0xFA,
		.flags = 0xC,
	};
	struct gdt_descriptor_t user_data = {  // User Mode Data Segment
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = 0xF2,
		.flags = 0xC
	};
	struct gdt_descriptor_t tss_desc = {  // Task State Segment
		.base = (uint32_t)(uintptr_t)&tss,
		.limit = sizeof(tss) - 1,
		.access_byte = 0x89,
		.flags = 0x0
	};
	
	_encode_entry(descriptors + 0*DESCRIPTOR_SIZE_BYTES, null);
	_encode_entry(descriptors + 1*DESCRIPTOR_SIZE_BYTES, kernel_code);
	_encode_entry(descriptors + 2*DESCRIPTOR_SIZE_BYTES, kernel_data);
	_encode_entry(descriptors + 3*DESCRIPTOR_SIZE_BYTES, user_code);
	_encode_entry(descriptors + 4*DESCRIPTOR_SIZE_BYTES, user_data);
	_encode_entry(descriptors + 5*DESCRIPTOR_SIZE_BYTES, tss_desc);

    gdt_set(DESCRIPTORS_ARRAY_SIZE - 1, (uint32_t)descriptors, 0);  // 0 offset, Flat Model
    gdt_reload_segments();

	__asm__ volatile ("ltr %0" : : "r"((uint16_t)0x28));  // Load TSS
}
