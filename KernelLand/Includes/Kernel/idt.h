/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: idt.h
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

#ifndef ARCH_X86_64_IDT_H
#define ARCH_X86_64_IDT_H

struct idt_gate_descriptor_t {
	// Entry point of ISR
	uint16_t offset_low;	    // offset bits 0..15
	uint16_t selector;          // a code segment selector in GDT or LDT
	uint8_t  zero;              // unused
	/**
	 * Type Attributes:
	 *   [0-3] Gate Type (4-bit):
	 *     Type of gate this Interrupt Descriptor.
	 *     The five valid type values are:
	 *       - 0b0101 (0x5): Task Gate (Offset unused, set to 0);
	 *       - 0b0110 (0x6): 16-bit Interrupt Gate;
	 *       - 0b0111 (0x7): 16-bit Trap Gate
	 *       - 0b1110 (0xE): 32-bit Interrupt Gate
	 *       - 0b1111 (0xF): 32-bit Trap Gate
	 *   [4] Zero (1-bit)
	 *   [5-6] Descriptor Privilege Level (2-bit):
	 *     CPU Privilege Levels which are allowed to access this interrupt.
	 *     Hardware interrupts are excluded from this.
	 *   [7] Present bit (1-bit):
	 *     Set to 1.
	 */
	uint8_t  type_attributes;    // gate type, dpl, and p fields
	uint16_t offset_high;        // offset bits 16..31
} __attribute__((packed));

struct idt_ptr_t {   // lidt loads this
	uint16_t limit;  // sizeof(table) - 1
	uint32_t base;   // start address of the table
} __attribute__((packed));

void idt_set_gate(uint8_t vector, uint32_t handler, uint16_t selector, uint8_t type_attr);
void idt_init(void);

#endif
