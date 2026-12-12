#pragma once

#include "cell.h"
#include "slice.h"

#include <stdint.h>

constexpr intptr_t Immediate = 0xFF;
constexpr intptr_t CompileOnly = 0xFF00;

uint8_t word_name_length(cell* word);
slice word_name(cell *word);
cell *flag(cell *word);
cell *CFA(cell *word);

cell *find_word(slice sli);
void undefined_word(slice sli);

void primitive_word(
        const char *name,
        void (*fn)(void));

void immediate(void);
void compile_only(void);
/*
 * dictionary entry
 * name-len: byte, name[name-len]
 * padding
 * next: cell *
 * flag: word (immediate, compile-only)
 * codefield: word
 * parameterfield: word[]
 */

void pstring(slice sli);
