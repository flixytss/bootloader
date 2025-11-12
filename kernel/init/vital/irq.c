#include <stdint.h>
#include "../../console.h"
#include "gdt_idt.h"
#include "idt.h"
#include "pic.h"
#include "irq.h"

#pragma GCC diagnostic ignored "-Wunused-parameter"

void irq_handler(registers_t *regs)
{
   if (regs->int_no >= 40)
   {
       outb(0xA0, 0x20);
   }
   outb(0x20, 0x20);

   if (interrupt_handlers[regs->int_no] != 0)
   {
       isr_t handler = interrupt_handlers[regs->int_no];
       handler(*regs);
   }
}
void register_interrupt_handler(u8 n, isr_t handler)
{
  interrupt_handlers[n] = handler;
}

u32 tick = 0;

static void timer_callback(registers_t regs)
{
   tick++;
   
   pic_send_eoi(0);
}
void init_timer(u32 frequency)
{
   register_interrupt_handler(IRQ0, &timer_callback);

   u32 divisor = 1193180 / frequency;

   outb(0x43, 0x36);

   u8 l = (u8)(divisor & 0xFF);
   u8 h = (u8)( (divisor>>8) & 0xFF );

   outb(0x40, l);
   outb(0x40, h);
}

#pragma GCC diagnostic pop