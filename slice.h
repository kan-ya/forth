#pragma once

#include <stdint.h>

typedef struct slice {
    uint8_t len;
    const char *adr;
} slice;

void printslice(slice sli);

slice strtosli(const char *stra);
