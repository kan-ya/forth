#include "primitive.h"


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
