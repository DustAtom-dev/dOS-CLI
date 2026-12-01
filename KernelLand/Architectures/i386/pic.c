/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: pic.c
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

#include <Kernel/pic.h>
#include <Kernel/ports.h>

// For old hardware
static inline void _delay(void) {
    outb(0x80, 0);
}

void pic_remap(void) {
    // Save masks
    uint8_t m1 = inb(0x21);
    uint8_t m2 = inb(0xA1);

    // ICW1: start init
    outb(0x20, 0x11);
    _delay();
    outb(0xA0, 0x11);
    _delay();

    // ICW2: vector offsets 32 and 40
    outb(0x21, 0x20);
    _delay();
    outb(0xA1, 0x28);
    _delay();

    // ICW3: cascade wiring
    outb(0x21, 0x04);
    _delay();
    outb(0xA1, 0x02);
    _delay();

    // ICW4: 8086 mode
    outb(0x21, 0x01);
    _delay();
    outb(0xA1, 0x01);
    _delay();

    // Mask everything (TODO: not mask everything)
    outb(0x21, 0xFF);
    _delay();
    outb(0xA1, 0xFF);      

    // TODO: outb(0x21, 0xFC) for exemple unmasks IRQ0 (timer) and IRQ1 (keyboard)
    (void)m1; (void)m2;
}

void pic_send_eoi(uint32_t int_no) {
    if (int_no >= 40)
        outb(0xA0, 0x20);  // slave PIC
        
    outb(0x20, 0x20);  // master PIC
}
