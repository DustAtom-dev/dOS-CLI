#ifndef ARCH_I386_INTERRUPT_HANDLER_H
#define ARCH_I386_INTERRUPT_HANDLER_H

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

#endif