#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "console.h"
#include "gdt_idt.h"

void kernel_main()
{
	init_descriptor_tables();

	terminal_writestring("Hello world!");

	asm volatile ("int $0x19");

	move_cursor();
}