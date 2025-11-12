#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wreturn-local-addr"
#pragma GCC diagnostic ignored "-Wunused-variable"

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
static enum vga_color text_color = VGA_COLOR_WHITE;
static uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

extern u8 inb(u16 port);
extern void outb(u16 port, u8 value);
extern void move_cursor();

extern size_t strlen(const char* str);
extern uint16_t vga_entry(unsigned char c, enum vga_color color);
extern void terminal_putchar(char c);
extern void terminal_putchar_custom(char c, u8 *x, u8 *y);
extern void terminal_write(const char* str, size_t data);
extern void terminal_writestring(const char* str);
extern size_t intlen(u16 num);
extern void print_hex_digit(u16 decimalNum);
extern void terminal_clear();
extern void show_registers();

#pragma GCC diagnostic pop