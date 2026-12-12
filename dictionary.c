#include "dictionary.h"

#include "error.h"
#include "mem.h"
#include "reg.h"

#include <stdio.h>


uint8_t word_name_length(cell *word) {
  return *(uint8_t *)word;
}
static uint8_t word_name_cells(cell *word) {
  uint16_t bytes = *(uint8_t*)word + 1;
  return (bytes+sizeof(cell)-1)/sizeof(cell);
}

slice word_name(cell *word) {
  slice ret = {
    .adr = (const char *)word+1,
    .len = word_name_length(word)
  };
  return ret;
}
cell *link_field(cell *word) {
  return word + word_name_cells(word);
}
cell *flag(cell *word) {
  return word + word_name_cells(word) + 1;
}
cell *CFA(cell *word) {
  return word + word_name_cells(word) + 2;
}

cell *find_word(slice sli) {
  cell *dict = Latest;
  for (; dict; dict=link_field(dict)->ptr) {
    uint8_t *uc = (void *)dict;
    if (*uc++ != sli.len) continue;
    uint8_t i = 0;
    for (i = 0; i < sli.len; i++) 
      if (uc[i] != (uint8_t)sli.adr[i]) break;
    if (i == sli.len) return dict;
  }
  return nullptr;
}

void undefined_word(slice sli) {
  printf("undefined word \"");
  printslice(sli);
  printf("\"\n");
  forth_throw(-13);
  return;
}

void primitive_word(
    const char *name,
    void(*fn)(void)) {
  cell *tempHere = Here;
  cell *oldLatest = Latest;
  pstring(strtosli(name));
  cell *entry = allot(3);
  entry[0].ptr = oldLatest;
  entry[1].num = 0;
  entry[2].fn = fn;
  Latest = tempHere;
}

void immediate(void) {
  flag(Latest)->num |= Immediate;
}
void compile_only(void) {
  flag(Latest)->num |= CompileOnly;
}

void pstring(slice sli) {
    uint16_t bytes = sli.len+1;
    uint8_t cells
      = (bytes + sizeof(cell) - 1) / sizeof(cell);
    unsigned char *arr
      = (unsigned char *)allot(cells);
    *arr++=sli.len;
    for (unsigned int i = 0; i < sli.len; i++)
        arr[i] = sli.adr[i];
}
