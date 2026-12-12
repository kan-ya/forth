#pragma once

#include "reg.h"
#include "slice.h"

#include <stdlib.h>


typedef struct optionInt {
    bool exist;
    intptr_t val;
} optionInt;

typedef enum: uint8_t {
    Interpret, Compile
} interpreterState;

extern interpreterState State;

extern cell *CompileHere;
extern cell *CompileLatest;


void run(void);

void outer_interpreter(void);
void inner_interpreter(cell *xt);

optionInt as_number(slice sli);

static inline void next(void) {
  W = IP++->ptr;
  if (!W || !W->fn) exit(1);
  W->fn();
}
