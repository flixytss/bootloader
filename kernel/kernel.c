#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "console.h"
#include "init/vital/gdt_idt.h"
#include "init/vital/irq.h"
#include "drivers/keyboard/keyboard.h"

void kernel_main()
{
	init_descriptor_tables();
	irq_install();
	init_timer(50);
	init_keyboard();

	sti();

	for(u16 key=0;key<128;key++)
	{
		print_hex_digit(keys_states[key]);
		terminal_putchar(' ');
	}

	while (1) {
		if(keys_states[KEY_A])
		{
			terminal_writestring("A Detected");
		}

		asm volatile("hlt");
	}
}