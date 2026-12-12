#pragma once

#include "cell.h"

constexpr uint8_t StackSize = 64;
extern cell Stack[StackSize];
extern cell *SP;
constexpr uint8_t ReturnStackSize = 64;
extern cell RStack[ReturnStackSize];
extern cell *RP;

uint8_t depth(void);
void push(cell item);
cell pop(void);
