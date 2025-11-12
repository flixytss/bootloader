#include "console.h"
#include "drivers/keyboard/keyboard.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

void memset(void* ptr, u8 c, size_t size)
{
    unsigned char* ptr_array = (unsigned char*)ptr;

    for(size_t i=0;i<size;i++)
    {
        ptr_array[i]=c;
    }
}
void memsetarray(void* to, void* from, size_t size)
{
    unsigned char* to_array = (unsigned char*)to;
    unsigned char* from_array = (unsigned char*)from;

    for(size_t i=0;i<size;i++)
    {
        to_array[i] = from_array[i];
    }
}

// IMPORTANT MEMORY FUNCTIONS

extern uint8_t _end;
#define KERNEL_HEAP_SIZE (1024 * 1024)
// #define HEAP_BASE ((block_header_t*)KERNEL_HEAP_START)

void print_heap_direction()
{
    print_hex_digit(_end);
}

typedef struct block_header
{
    size_t size;
    bool free;
    struct block_header* next;
} block_header_t;

// static block_header_t* free_list = HEAP_BASE;