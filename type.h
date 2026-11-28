#pragma once
#include <stdint.h>

typedef union {
  intptr_t val;
  void (*fn)(void);
  void *ptr;
} cell;

typedef struct slice {
    uint8_t len;
    const char *adr;
} slice;

typedef struct {
    bool exist;
    cell val;
} optionCell;

typedef enum: uint8_t {
    Interpret, Compile
} interpreterState;

typedef void (fn)(void);
