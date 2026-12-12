#include "input.h"

#include "error.h"

#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include <stdint.h>


char InputBuffer[BlockSize + 1] = {};
uint16_t IN = 0;

inputSource InputStack[InputStackSize] = {};
inputSource *ISP = InputStack;


void block_copy(block src, block dest) {
  for (int i = 0; i < BlockSize; i++) {
    dest[i] = src[i];
  }
}

ptrdiff_t idepth(void) {
  return (ptrdiff_t)(ISP - InputStack);
}
void ipush(inputSource item) {
  if (idepth() >= InputStackSize) {
    printf("input stack overflow\n");
    exit(1);
  }
  *ISP++ = item;
}
inputSource ipop(void) {
  if (idepth() <= 0) {
    printf("input stack underflow\n");
    exit(1);
  }
  return *--ISP;
}

inputSource itop(void) {
  if (idepth() <= 0) {
    printf("input stack underflow\n");
    exit(1);
  }
    return *(ISP-1);
}


FILE *open_file(const char *name) {
  FILE *fp = fopen(name, "r");
  if (fp == nullptr) {
    perror("ファイルが開けません");
    forth_throw(-38);
  }
  return fp;
}

char inputbuffer(uint16_t cursor) {
  if (cursor > BlockSize) {
    printf("out of bounds input buffer access\n");
    return '\0';
  }
  return InputBuffer[cursor];
}
uint16_t right(void) {
  return (IN < BlockSize)? ++IN: IN;
}

slice next_token(void) {
  slice ret = {.adr = nullptr, .len = 0};
  while (isspace((unsigned char)inputbuffer(IN)) &&
         inputbuffer(IN) != '\0')
    right();
  ret.adr = InputBuffer + IN;
  while (!isspace((unsigned char)inputbuffer(IN)) &&
         inputbuffer(IN) != '\0') {
    if (ret.len == UINT8_MAX) {
      printf("too long word name\n");
      return ret;
    }
    ret.len++;
    right();
  }
  return ret;
}

bool refill() {
  IN = 0;
  inputSource *src = ISP - 1;
  int i = 0, c;
  if (src->fp) {
    while (i < BlockSize &&
           (c = fgetc(src->fp)) != EOF) {
      InputBuffer[i++] = c;
      if (c == '\n') break;
    }
  } else {
    while (i < BlockSize &&
           src->cursor < BlockSize)
      InputBuffer[i++] = src->block[src->cursor++];
  }
  InputBuffer[i] = '\0';
  return i > 0;
}

void close_source(void) {
  inputSource done = ipop();
  if (done.fp) fclose(done.fp);
}

