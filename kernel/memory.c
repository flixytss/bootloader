#include "console.h"
#include "drivers/keyboard/keyboard.h"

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

#define MEMORY_SIZE (size_t)2048

struct Block{
    void *index[MAX_LEN];
    bool using;
} Block;

struct Block *Blocks[MEMORY_SIZE];

struct Block *getblock()
{
    static struct Block ptr;

    for(size_t index=0;index<MEMORY_SIZE;index++)
    {
        if(!(Blocks[index]->using))
        {
            memset(Blocks[index]->index, 0, MEMORY_SIZE);
            Blocks[index]->using=true;
            return Blocks[index];
        }
        return &ptr;
    }
    return NULL;
}
struct Block *malloc()
{
    struct Block *ptr = getblock();
    
    if(!ptr)
    {
        return NULL;
    }

    return ptr;
}
int free(struct Block *ptr)
{
    ptr->using=false;
    if(!ptr)
    {
        return 1;
    }
    return 0;
}