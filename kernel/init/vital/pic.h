#pragma once

#include "gdt_idt.h"

extern volatile u32 CountDown;
extern unsigned read_pit_count(void);
extern void set_pit_count(unsigned count);
extern void sleep(u32 millis);
extern void pic_remap(u8 offset1, u8 offset2);