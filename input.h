#pragma once
// 1行が1024バイト以上のファイルは正常に読み込めない
// 1024文字以上の文字列は正常にevalできない
#include "slice.h"

#include <stddef.h>
#include <stdio.h>


constexpr uint16_t BlockSize = 1024;
typedef char block[BlockSize];

extern char InputBuffer[BlockSize+1];
extern uint16_t IN;


typedef struct {
    FILE *fp;
    char *block;
    uint16_t cursor; // IN
} inputSource;


constexpr uint8_t InputStackSize = 64;
extern inputSource InputStack[InputStackSize];
extern inputSource *ISP;

void block_copy(block src, block dest);

ptrdiff_t idepth(void);
void ipush(inputSource item);
inputSource ipop(void);
inputSource itop(void);

FILE *open_file(const char *name);

slice next_token(void);

bool refill();

void close_source(void);
