#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define VGA_MEMORY 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

enum vga_color {
	VGA_COLOR_BLACK = 0,
	VGA_COLOR_BLUE = 1,
	VGA_COLOR_GREEN = 2,
	VGA_COLOR_CYAN = 3,
	VGA_COLOR_RED = 4,
	VGA_COLOR_MAGENTA = 5,
	VGA_COLOR_BROWN = 6,
	VGA_COLOR_LIGHT_GREY = 7,
	VGA_COLOR_DARK_GREY = 8,
	VGA_COLOR_LIGHT_BLUE = 9,
	VGA_COLOR_LIGHT_GREEN = 10,
	VGA_COLOR_LIGHT_CYAN = 11,
	VGA_COLOR_LIGHT_RED = 12,
	VGA_COLOR_LIGHT_MAGENTA = 13,
	VGA_COLOR_LIGHT_BROWN = 14,
	VGA_COLOR_WHITE = 15,
};

static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;
static enum vga_color text_color = VGA_COLOR_BLUE;
static uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

static u8 inb(u16 port)
{
	u8 result;
	asm volatile("inb %1, %0" : "=a" (result) : "dN" (port));
	return result;
}
static void outb(u16 port, u8 value)
{
    asm volatile ("outb %1, %0" : : "dN" (port), "a" (value));
}
static void move_cursor()
{
	u16 cursor_location = cursor_y * VGA_WIDTH + cursor_x;
	outb(0x3D4, 14);
	outb(0x3D5, cursor_location>>8);
	outb(0x3D4, 15);
	outb(0x3D5, cursor_location);
}

static size_t strlen(const char* str)
{
    size_t len=0;
    while(str[len])
        len++;
    return len;
}
static inline uint16_t vga_entry(unsigned char c, enum vga_color color)
{
	return (uint16_t) c | (uint16_t) color << 8;
}
static inline void terminal_putchar(char c)
{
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
}
static inline void terminal_write(const char* str, size_t data)
{
    for(size_t i=0;i<data;i++)
	{
		terminal_putchar(str[i]);
	}
}
static inline void terminal_writestring(const char* str)
{
	terminal_write(str, strlen(str));
}
static char* int_to_char(int num) {
    int i = 0;
    int is_negative = 0;

    char buffer[12];

    if (num == 0) {
        buffer[i++] = '0';
        buffer[i] = '\0';
        return 0;
    }

    if (num < 0) {
        is_negative = 1;
        num = -num;
    }

    while (num > 0) {
        buffer[i++] = (num % 10) + '0';
        num /= 10;
    }

    if (is_negative) {
        buffer[i++] = '-';
    }

    buffer[i] = '\0';

    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = buffer[start];
        buffer[start] = buffer[end];
        buffer[end] = temp;
        start++;
        end--;
    }

	return buffer;
}
static void print_hex_digit(int decimalNum) {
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
    terminal_putchar('\n');
}