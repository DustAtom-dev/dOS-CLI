/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: interrupt_handler.c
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
#include <stdbool.h>

#include <sys/syscall.h>

#include <Kernel/addr_space.h>
#include <Kernel/apic.h>
#include <Kernel/pic.h>
#include <Kernel/pit.h>
#include <Kernel/panic.h>
#include <Kernel/serial.h>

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
	ss;	      // RPL == 3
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
		case EXCEPTION_SEGMENT_NOT_PRESENT:
		case EXCEPTION_STACK_SEGMENT:
		case EXCEPTION_GP:
		case EXCEPTION_PAGE_FAULT:
		case EXCEPTION_ALIGN:
		case EXCEPTION_CONTROL:
		case EXCEPTION_VMM:
		case EXCEPTION_SECURITY:
			err_code = true;
		default:
			break;
	}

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

	panic("exception");
}

void _irq_handler(struct regs_t* registers) {
	uint32_t int_no = registers->int_no;

	// IRQ0 (vector 32): PIT
	if (int_no == 32) {
		pit_irq_handler();
		return;
	}

	// IRQ4 (vector 36): COM1
	if (int_no == 36) {
		serial_irq_handler();
		return;
	}

	// TODO: add other IRQs
}

static void syscall_finish(struct regs_t* registers, int result) {
	if (result < 0) {
		registers->eax = (uint32_t)(-(int)errno);
	} else {
		registers->eax = (uint32_t)result;
	}
}

/*
 * Syscall number: EAX.
 * Arguments: EBX, ECX, EDX, ESI and EDI.
 * Return: EAX.
 */
void _syscall_handler(struct regs_t* registers) {
	const bool from_user = (registers->cs & 3) == 3;
	const struct addr_space_t* const space = addr_space_current();

	const uint32_t number = registers->eax;
	const uint32_t arg1   = registers->ebx;
	const uint32_t arg2   = registers->ecx;
	const uint32_t arg3   = registers->edx;
	// TODO(future)
	// arg4 = esi ...
	// arg5 = edi ...

	switch (number) {
		case SYS_EXIT:
			sys_exit((int)arg1);
			break;

		case SYS_READ:
		case SYS_WRITE: {
			if (
				from_user
				&& !addr_space_check_user_buffer(space, (const void*)(uintptr_t)arg2, (size_t)arg3)
			) {
				// Kernel pointer   -->    EINVAL
				errno = EINVAL;
				syscall_finish(registers, -1);
				break;
			}

			const void* buf = (const void*)(uintptr_t)arg2;
			const size_t len = (size_t)arg3;

			const int result = (number == SYS_WRITE)
				? sys_write((int)arg1, buf, len)
				: sys_read((int)arg1, (void*)buf, len);

			syscall_finish(registers, result);
			break;
		}

		case SYS_MEMINFO:
			syscall_finish(registers, sys_meminfo());
			break;

		case SYS_CLEAR:
			syscall_finish(registers, sys_clear());
			break;

		case SYS_TIME: {
			uint64_t* const out = (uint64_t*)(uintptr_t)arg1;
			syscall_finish(registers, sys_time(out));
			break;
		}

		case SYS_SLEEP:
			syscall_finish(registers, sys_sleep((uint32_t)arg1));
			break;

		case SYS_PCI_SCAN: {
			struct pci_device_t* const out = (struct pci_device_t*)(uintptr_t)arg1;
			syscall_finish(registers, sys_pci_scan(out, (size_t)arg2));
			break;
		}

		default:
			errno = ENOSYS;
			syscall_finish(registers, -1);
			break;
	}
}


void isr_dispatch(struct regs_t* registers) {
	if (registers->int_no < 32) {
		_exception_handler(registers);
	} else if (registers->int_no < 48) {
		_irq_handler(registers);
		pic_send_eoi(registers->int_no);
	} else if (registers->int_no == 0x80) {
		_syscall_handler(registers);
	} else if (registers->int_no >= APIC_VECTOR_BASE) {
		apic_irq_handler(registers->int_no);
	} else {
		errno = EINVAL;
		perror("kernel: received unhandled software interrupt!");
	}
}
