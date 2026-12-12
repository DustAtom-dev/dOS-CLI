/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: idt.c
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
#include <stddef.h>

#include <Kernel/idt.h>

#define IDT_ENTRIES 256

// Static memory starts zeroed, unset gates are not present
static struct idt_gate_descriptor_t idt[IDT_ENTRIES];
static struct idt_ptr_t idtr;

static inline uint16_t _build_segment_selector(uint8_t rpl, uint8_t ti, uint16_t index) {
    return (uint16_t)((rpl & 0x3) | ((ti & 0x1) << 2) | (index << 3));
}

void idt_set_gate(uint8_t vector, uint32_t handler, uint16_t selector, uint8_t type_attr) {
    idt[vector].offset_low      = handler & 0xFFFF;
    idt[vector].selector        = selector;
    idt[vector].zero            = 0;
    idt[vector].type_attributes = type_attr;
    idt[vector].offset_high     = (uint16_t)((handler >> 16) & 0xFFFF);
}

extern uint32_t isr_stub_table[IDT_ENTRIES];  // isr_stubs.S
void idt_init(void) {
    uint16_t kcode = _build_segment_selector(0, 0, 1);
    for (size_t i = 0; i < IDT_ENTRIES; i++) {
        idt_set_gate((uint8_t)i, isr_stub_table[i], kcode, 0x8E);
    }
    // Vector 0x80 needs DPL 3
    idt_set_gate(0x80, isr_stub_table[0x80], kcode, 0xEE);

    idtr.limit = sizeof(idt) - 1;
    idtr.base  = (uint32_t)(uintptr_t)idt;
    __asm__ volatile ("lidt %0" : : "m"(idtr));
}
