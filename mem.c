#include "mem.h"

#include "error.h"
#include "reg.h"

#include <stdio.h>


cell Memory[MemorySize] = {};


void compile(cell item) {
  if (Here >= Memory + MemorySize) forth_throw(-8);
  *Here++ = item;
}

cell *allot(uint16_t cells) {
  if (Here + cells >= Memory + MemorySize)
    forth_throw(-8);
  cell *ret = Here;
  Here += cells;
  return ret;
}
