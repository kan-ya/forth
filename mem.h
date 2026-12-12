#pragma once

#include "cell.h"

#include <stdint.h>

constexpr uint16_t MemorySize = UINT16_MAX;
extern cell Memory[MemorySize];

void compile(cell item);

cell *allot(uint16_t cells);
