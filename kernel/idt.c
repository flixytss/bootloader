#include "console.h"

#include <stddef.h>
#include <stdbool.h>

#include "idt.h"

void isr_handler(registers_t regs)
{
   terminal_writestring("recieved interrupt: ");
   print_hex_digit(regs.int_no);
   terminal_putchar('\n');
} 