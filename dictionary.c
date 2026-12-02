#include "dictionary.h"

#include "reg_and_stack.h"
#include "primitive.h"
#include "util.h"

#include <ctype.h>
#include <stdint.h>

static inline uint8_t word_name_cells(cell *word) {
  uint16_t bytes = *(uint8_t*)word + 1;
  return (bytes+sizeof(cell)-1)/sizeof(cell);
}

void primitive_word(const char *name, fn *func) {
  cell *tempHere = Here;
  cell *oldLatest = Latest;
  string(strtosli(name));
  cell *entry = allot(3);
  entry[0].ptr=oldLatest;
  entry[1].val=0;
  entry[2].fn=func;
  Latest=tempHere;
}
cell *find_word(slice sli) {
  for (cell *dict=Latest; dict; dict=next_word(dict)) {
    unsigned char *uc = (void *)dict;
    if (*uc++ != sli.len) continue;
    unsigned int i = 0;
    for (i = 0; i < sli.len; i++)
      if (uc[i] != (unsigned char)sli.adr[i]) break;
    if (i == sli.len) return dict;
  }
  return nullptr;
}
cell *next_word(cell *dict) {
  return (dict+word_name_cells(dict))->ptr;
}
void word_not_found(slice sli) {
  putchar('"');
  for (unsigned int i = 0; i < sli.len; i++)
    putchar(sli.adr[i]);
  printf("\" is not found\n");
  return;
}

cell *CFA(cell *word) {
  return word + word_name_cells(word) + 2;
}
cell *flag(cell *word) {
  return word + word_name_cells(word) + 1;
}

slice next_token(const char **src) {
  slice ret = {0, nullptr};
  if (!src || !*src) return ret;
  while (**src!='\0'&&isspace((unsigned char)**src)) (*src)++;
  ret.adr=*src;
  while (**src!='\0'&&!isspace((unsigned char)**src)) {
    if (ret.len == UINT8_MAX) tls();
    ret.len++;
    (*src)++;
  }
  return ret;
}
