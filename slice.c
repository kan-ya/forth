#include "slice.h"

#include "cell.h"
#include "mem.h"

#include <stdio.h>
#include <string.h>


void printslice(slice sli) {
  for (int i = 0; i < sli.len; i++)
    putchar(sli.adr[i]);
}
slice strtosli(const char *str) {
  slice ret = {.adr = nullptr, .len = 0};
  uint16_t len = strlen(str);
  if (len > UINT8_MAX) {
    printf("too long string to slice\n");
    return ret;
  }
  ret = (slice){.adr = str, .len = len};
  return ret;
}
