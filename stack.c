#include "stack.h"

#include "error.h"

#include <stdio.h> 


cell Stack[StackSize] = {};
cell *SP = Stack;
cell RStack[ReturnStackSize] = {};
cell *RP = RStack;


uint8_t depth(void) {
  return (uint8_t)(SP-Stack);
}

void push(cell item) {
  if (depth() >= StackSize) forth_throw(-3);
  *SP++ = item;
}

cell pop(void)  {
  if (depth() <= 0) forth_throw(-4);
  return *--SP;
}
