#include "console.h"

#include <stddef.h>
#include <stdbool.h>

void memset(void* ptr, u8 c, size_t size)
{
    unsigned char* ptr_array = (unsigned char*)ptr;

    for(size_t i=0;i<size;i++)
    {
        ptr_array[i]=c;
    }
}