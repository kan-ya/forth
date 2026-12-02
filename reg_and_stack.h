#pragma once

#include "type.h"

constexpr unsigned char StackSize=64;
constexpr unsigned char RStackSize=64;
constexpr unsigned char CStackSize=64;//ControlStack

extern cell *SP,  Stack[StackSize];
extern cell *RP, RStack[RStackSize];
extern cell *CP, CStack[CStackSize];

extern cell *IP, *W;
extern cell *Here, *Latest;

extern interpreterState State;

extern const char *Input;
