#include "primitive.h"

#include "dictionary.h"
#include "util.h"

#include <stddef.h>

cell *allot(uint16_t count) {
  if (Here > Memory + MemorySize ||
      count > Memory + MemorySize - Here) oom();
  cell *ret = Here;
  Here += count;
  return ret;
}

void docol(void) {
  nest();
  IP = W + 1; }
void uncol(void) {
  unnest(); }
void literal(void) {
  push(*IP++);
}

void print(void) {
  printf("%" PRIdPTR " ", pop().val);
}

void colon(void) {
  cell *word = Here;
  cell *oldLatest = Latest;
  slice name = next_token(&Input);
  if (name.len == 0) {
    printf("zero length name word\n");
    return;
  }
  string(name);
  cell *entry = allot(3);
  entry[0].ptr= oldLatest;
  entry[1].val = 0;
  entry[2].fn  = docol;
  Latest = word;
  State = Compile;
}
void semicolon(void) {
  Here++->ptr = CFA(find_word(strtosli("exit")));
  State = Interpret;
}
void immediate(void) {
  flag(Latest)->val = ~0;
}

void branch_if_zero(void) {
  intptr_t offset = IP++->val;
  if (pop().val == 0) IP += offset;
  return;
}
void branch(void) {
  intptr_t offset = IP++->val;
  IP += offset;
}

void forth_if(void) {
  cell *entry = allot(2);
  entry[0].ptr = CFA(find_word(strtosli("0branch")));
  entry[1].val = 0;
  cpush((cell){.ptr = entry+1});
}
void forth_then(void) {
  cell *placeholder = cpop().ptr;
  ptrdiff_t offset = Here - (placeholder+1);
  placeholder->val = offset;
}
void forth_else(void) {
  cell *entry = allot(2);
  entry[0].ptr = CFA(find_word(strtosli("branch")));
  cell *elsePlaceholder = cpop().ptr;
  ptrdiff_t offset = Here - (elsePlaceholder+1);
  elsePlaceholder->val = offset;
  cpush((cell){.ptr = entry+1});
}

void display_stack(void) {
  if (SP-Stack == 0) printf("<-top\n");
  for (unsigned int i = 0; i < SP-Stack; i++)
    printf("%" PRIdPTR " ", Stack[i].val);
  putchar('\n');
}

void dup(void) {
  push(SP[-1]);
}
void drop(void) {
  pop();
}
void swap(void) {
  if (SP < Stack+2) return;
  cell temp = SP[-1];
  SP[-1] = SP[-2];
  SP[-2] = temp;
}
void over(void) {
  ptrdiff_t depth = SP-Stack;
  if (depth<2) so();
  push(*(SP-2));
}

void add(void) {
  push((cell){pop().val + pop().val});
}
void sub(void) {
  intptr_t minuend = pop().val;
  intptr_t subtrahend = pop().val;
  push((cell){subtrahend - minuend});
}
void mul(void) {
  push((cell){pop().val * pop().val});
}
void divi(void) {
  intptr_t divisor = pop().val;
  intptr_t dividend = pop().val;
  if (divisor == 0) zd();
  push((cell){dividend / divisor});
}

void is_zero(void) {
  push(pop().val == 0? (cell){-1}: (cell){0});
}
void invert(void) {
  push((cell){~pop().val});
}
void and(void) {
  push((cell){pop().val & pop().val});
}
void or(void) {
  push((cell){pop().val | pop().val});
}
void xor(void) {
  push((cell){pop().val ^ pop().val});
}

void lt(void) {
  intptr_t r = pop().val;
  intptr_t l = pop().val;
  push((cell){l < r ? -1 : 0});
}
void lte(void) {
  intptr_t r = pop().val;
  intptr_t l = pop().val;
  push((cell){l <= r ? -1 : 0});
}
