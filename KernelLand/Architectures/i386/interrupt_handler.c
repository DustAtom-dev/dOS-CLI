/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: interrupt_handler.c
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

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include <Kernel/pic.h>

struct regs_t {
    uint32_t
    gs,
    fs,
    es,
    ds,
    edi,
    esi,
    ebp,
    esp,
    ebx,
    edx,
    ecx,
    eax,
    int_no,
    err_code,
    eip,
    cs,
    eflags,
    useresp,  // RPL == 3
    ss;       // RPL == 3
};

static const char* exception_names[32] = {
    "Divide Error",
    "Debug",
    "NonMaskable external Interrupt",
    "Breakpoint",
    "Overflow",
    "BOUND Range Exceeded",
    "Invalid Opcode (Undefined Opcode)",
    "Device Not Available (No Math Coprocessor)",
    "Double Fault",
    "Coprocessor Segment Overrun (reserved)",
    "Invalid TSS",
    "Segment Not Present",
    "Stack-Segment Fault",
    "General Protection",
    "Page Fault",
    "Reserved",
    "x87 FPU Floating-Point Error (Math Fault)",
    "Alignment Check", 
    "Machine Check",
    "SIMD Floating-Point Exception",
    "Virtualization Exception",
    "Control Protection Exception",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Hypervisor Injection",
    "VMM Communication",
    "Security", 
    "Reserved"
};

void _exception_handler(struct regs_t* registers) {
    // TODO:
    // Print error code (exception_names[registers->int_no])
    // Print eip
    // For PF ((int)16): read cr2:
    // uint32_t cr2;
    // __asm__ volatile ("mov %%cr2, %0" : "=r"(cr2));

    perror("Received exception.");
    abort();
}

void _irq_handler(struct regs_t* registers) {
    // TODO
    puts("Received IRQ.");
}

void _syscall_handler(struct regs_t* registers) {
    // TODO
    puts("Received syscall.");
}


void isr_dispatch(struct regs_t* registers) {
    if (registers->int_no < 32) {
        _exception_handler(registers);
    } else if (registers->int_no < 48) {
        _irq_handler(registers);
        pic_send_eoi(registers->int_no);
    } else if (registers->int_no == 0x80) {
        _syscall_handler(registers);
    } else {
        // Unhandled software interrupt
        perror("Received unhandled software interrupt!");
    }
}