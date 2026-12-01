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

void isr_dispatch(struct regs_t* registers) {
    // registers->int_no tells you which vector fired
    // e.g. write to VGA text memory, or halt on exceptions

    // temp
    (void)registers;
    perror("Interrupt!");
}