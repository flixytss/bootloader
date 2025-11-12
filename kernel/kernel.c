#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "console.h"
#include "init/vital/gdt_idt.h"
#include "init/vital/irq.h"
#include "init/vital/pic.h"
#include "drivers/keyboard/keyboard.h"
#include "memory.h"

void kernel_main()
{
	init_descriptor_tables();
	irq_install();
	pic_remap(0x20, 0x28);
	init_timer(50);
	init_keyboard();

	sti();

	print_heap_direction();

	while (1) {

		asm volatile("hlt");
	}
}