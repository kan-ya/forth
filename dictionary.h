#pragma once

#include "reg_and_stack.h"
#include "type.h"
#include "primitive.h"
#include "util.h"

#include <ctype.h>
#include <stdint.h>

constexpr uint16_t MemorySize=1024;
extern cell Memory[MemorySize];

void primitive_word(const char *name, fn *func);
cell *find_word(slice sli);
cell *next_word(cell *dict);
void word_not_found(slice sli);

cell *CFA(cell *word);
cell *flag(cell *word);

slice next_token(const char **src);

/* dictionary entry
 * name length: u8
 * name: uc[name length]
 * next: cell*
 * flag: uc
 * code field: cell
 * prameter field: cell[]
 */
