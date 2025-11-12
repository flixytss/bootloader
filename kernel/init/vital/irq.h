#pragma once

#include "idt.h"
#include "irq.h"

#define IRQ0 32
#define IRQ1 33
#define IRQ2 34
#define IRQ3 35
#define IRQ4 36
#define IRQ5 37
#define IRQ6 38
#define IRQ7 39
#define IRQ8 40
#define IRQ9 41
#define IRQ10 42
#define IRQ11 43
#define IRQ12 44
#define IRQ13 45
#define IRQ14 46
#define IRQ15 47

typedef void (*isr_t)(registers_t);
static isr_t interrupt_handlers[256] = {0};

extern void init_timer(u32 frequency);
extern void register_interrupt_handler(u8 n, isr_t handler);