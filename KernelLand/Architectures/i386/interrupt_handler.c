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
#include <stdbool.h>

#include <Kernel/pic.h>

enum exception_vectors {
    EXCEPTION_DIVIDE = 0,
    EXCEPTION_DEBUG = 1,
    EXCEPTION_NMI = 2,
    EXCEPTION_BREAKPOINT = 3,
    EXCEPTION_OVERFLOW = 4,
    EXCEPTION_BOUND = 5,
    EXCEPTION_OPCODE = 6,
    EXCEPTION_MATH_COPROC = 7,
    EXCEPTION_DOUBLE_FAULT = 8,
    EXCEPTION_COPROC_OVERRUN = 9,
    EXCEPTION_TSS = 10,
    EXCEPTION_SEGMENT_NOT_PRESENT = 11,
    EXCEPTION_STACK_SEGMENT = 12,
    EXCEPTION_GP = 13,
    EXCEPTION_PAGE_FAULT = 14,
    EXCEPTION_X87_FLOAT = 16,
    EXCEPTION_ALIGN = 17,
    EXCEPTION_MACHINE = 18,
    EXCEPTION_SIMD_FLOAT = 19,
    EXCEPTION_VIRTUALIZATION = 20,
    EXCEPTION_CONTROL = 21,
    EXCEPTION_HYPERVISOR = 28,
    EXCEPTION_VMM = 29,
    EXCEPTION_SECURITY = 30,
};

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
    bool pf = registers->int_no == (uint32_t)EXCEPTION_PAGE_FAULT;
	bool err_code = false;
    uint32_t cr2 = 0;
    if (pf) {
        // Page Fault
        __asm__ volatile ("mov %%cr2, %0" : "=r"(cr2));
	}
	switch (registers->int_no) {
		case EXCEPTION_DOUBLE_FAULT:
		case EXCEPTION_TSS:
		case EXCEPTION_PAGE_FAULT:
		case EXCEPTION_ALIGN:
		case EXCEPTION_CONTROL:
		case EXCEPTION_VMM:
		case EXCEPTION_SECURITY:
			err_code = true;
		default:
			break;
	}

    printf("kernel: PANIC\n");
    printf(
        "- Exception: %s (err_no: 0x%X)",
        exception_names[registers->int_no],
        registers->int_no
    );

	if (err_code) {
		printf(" (err_code: 0x%X)", registers->err_code);
	}
	printf(";\n");
    if (pf) {
        printf(
            "- Type: %s, %s, %s;\n",
            registers->err_code & 1 ? "Protection Violation" : "Missing Page",  // bit 0
            (registers->err_code & 2) >> 1 ? "Write" : "Read",                  // bit 1
            (registers->err_code & 4) >> 2 ? "User-Mode" : "Kernel-Mode"        // bit 2
        );
    }

    printf("- Registers dump:\n");
    printf("    * EAX: 0x%X;\n", registers->eax);
    printf("    * EBX: 0x%X;\n", registers->ebx);
    printf("    * ECX: 0x%X;\n", registers->ecx);
    printf("    * EDX: 0x%X;\n", registers->edx);
    printf("    * EBP: 0x%X;\n", registers->ebp);
    printf("    * EIP: 0x%X;\n", registers->eip);
    printf("    * ESI: 0x%X;\n", registers->esi);
    printf("    * EDI: 0x%X;\n", registers->edi);
	printf("    * CS    : 0x%X;\n", registers->cs);
	printf("    * EFLAGS: 0x%X;\n", registers->eflags);

    if ((registers->cs & 3) == 3) {
        printf("    * User ESP: 0x%X;\n", registers->useresp);
		printf("    * User SS : 0x%X;\n", registers->ss);
    }
    if (registers->int_no == (uint32_t)EXCEPTION_PAGE_FAULT) {
        printf("    * CR2: 0x%X.\n", cr2);
	}

	halt();  // libk
}

void _irq_handler(struct regs_t* registers) {
    // TODO
    (void)registers;
    puts("Received IRQ.");
}

void _syscall_handler(struct regs_t* registers) {
    // TODO
    (void)registers;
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