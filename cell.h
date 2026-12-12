#pragma once

#include <stdint.h>

typedef union cell {
    intptr_t num;
    void *ptr;
    void (*fn)(void);
} cell;

