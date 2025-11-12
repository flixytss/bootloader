#include "../../console.h"

#include <stddef.h>
#include <stdbool.h>

#include "idt.h"

#pragma GCC diagnostic ignored "-Wunused-parameter"

void isr_handler(registers_t regs)
{
   terminal_writestring("recieved interrupt: ");
   if(!(regs.int_no==0xd))
   {
      print_hex_digit(regs.int_no);
   } else
   {
      text_color=VGA_COLOR_RED;
      terminal_writestring("FATAL ERROR");
      terminal_putchar('\n');
   }
   terminal_putchar('\n');
}
#pragma GCC diagnostic pop