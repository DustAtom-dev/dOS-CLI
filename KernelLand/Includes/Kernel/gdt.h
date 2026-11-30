#ifndef ARCH_I386_GDT_H
#define ARCH_I386_GDT_H

#include <stdint.h>

extern void gdt_set(uint16_t limit, uint32_t base, uint32_t offset);  // gdt.S
extern void gdt_reload_segments(void);  // gdt.S

struct gdt_descriptor_t {
	uint32_t base;
	uint32_t limit;
	uint8_t access_byte;
	uint8_t flags;
};

void gdt_init(void);

#endif