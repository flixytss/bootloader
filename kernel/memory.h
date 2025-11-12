#pragma once

#include "console.h"

#include <stddef.h>
#include <stdbool.h>

extern void memset(void* ptr, u8 c, size_t size);
extern void memsetarray(void* to, void* from, size_t size);
extern void print_heap_direction();