#include <stddef.h>
#include <stdbool.h>

#include "console.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wreturn-local-addr"

u8 inb(u16 port)
{
	u8 result;
	asm volatile("inb %1, %0" : "=a" (result) : "dN" (port));
	return result;
}
void outb(u16 port, u8 value)
{
    asm volatile ("outb %1, %0" : : "dN" (port), "a" (value));
}
void move_cursor()
{
	u16 cursor_location = cursor_y * VGA_WIDTH + cursor_x;
	outb(0x3D4, 14);
	outb(0x3D5, cursor_location>>8);
	outb(0x3D4, 15);
	outb(0x3D5, cursor_location);
}
size_t strlen(const char* str)
{
    size_t len=0;
    while(str[len])
        len++;
    return len;
}
uint16_t vga_entry(unsigned char c, enum vga_color color)
{
	return (uint16_t) c | (uint16_t) color << 8;
}
void terminal_putchar(char c)
{
    if(cursor_y==VGA_HEIGHT)
    {
        cursor_y=0;
    }
    if(c=='\n')
	{
		cursor_y++;
		cursor_x=0;
		return;
	}
	if(c=='\r')
	{
		cursor_x=0;
		return;
	}
    uint16_t location = cursor_y*80+cursor_x;
    terminal_buffer[location]=vga_entry(c, text_color);
	cursor_x++;

    move_cursor();
}
void terminal_putchar_custom(char c, u8 *x, u8 *y)
{
	if(c=='\n')
	{
		(*y)++;
		(*x)=0;
		return;
	}
	if(c=='\r')
	{
		(*x)=0;
		return;
	}
    uint16_t location = *y*80+*x;
    terminal_buffer[location]=vga_entry(c, text_color);
	(*x)++;
}
void terminal_write(const char* str, size_t data)
{
    for(size_t i=0;i<data;i++)
	{
		terminal_putchar(str[i]);
	}
}
void terminal_writestring(const char* str)
{
	terminal_write(str, strlen(str));
}
size_t intlen(u16 num)
{
    u16 a = num;
    size_t i = 0;

    while(a>0)
    {
        i++;
        a = a / 10;
    }

    return i;
}
void print_hex_digit(u16 decimalNum) {
    char hexDigits[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
    char hexResult[32];
    int i = 0;

    if (decimalNum == 0) {
        hexResult[i++] = '0';
    } else {
        while (decimalNum > 0) {
            int remainder = decimalNum % 16;
            hexResult[i++] = hexDigits[remainder];
            decimalNum /= 16;
        }
    }

    hexResult[i] = '\0';

    terminal_writestring("0x");
    for (int j = i - 1; j >= 0; j--) {
        terminal_putchar(hexResult[j]);
    }
}
void terminal_clear()
{
	for(size_t x=0;x<VGA_WIDTH;x++)
	{
		for(size_t y=0;y<VGA_HEIGHT;y++)
		{
			const u16 location = y*80+x;
			terminal_buffer[location]=vga_entry(' ', VGA_COLOR_WHITE);

			cursor_x=0;
			cursor_y=0;
		}
	}
}
void show_registers()
{
    terminal_writestring("registers: \n");

    u16 ax;
    u16 dx;
    u16 bx;
    u16 cx;
    u16 cs;

    asm volatile("mov %%ax, %0" : "=r"(ax));
    asm volatile("mov %%dx, %0" : "=r"(dx));
    asm volatile("mov %%bx, %0" : "=r"(bx));
    asm volatile("mov %%cx, %0" : "=r"(cx));
    asm volatile("mov %%cs, %0" : "=r"(cs));

    terminal_writestring("AX: ");
    print_hex_digit(ax);
    terminal_putchar('\n');
    terminal_writestring("DX: ");
    print_hex_digit(dx);
    terminal_putchar('\n');
    terminal_writestring("BX: ");
    print_hex_digit(bx);
    terminal_putchar('\n');
    terminal_writestring("CX: ");
    print_hex_digit(cx);
    terminal_putchar('\n');
    terminal_writestring("CS: ");
    print_hex_digit(cs);
    terminal_putchar('\n');
}

#pragma GCC diagnostic pop