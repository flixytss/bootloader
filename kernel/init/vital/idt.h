#pragma once

#include "../../console.h"

#include <stddef.h>
#include <stdbool.h>

typedef struct registers
{
    u32 ds;
    u32 edi, esi, ebp, esp, ebx, edx, ecx, eax;
    u32 int_no, err_code;
    u32 eip, cs, eflags, useresp, ss;
} registers_t;

extern void isr_handler(registers_t regs);