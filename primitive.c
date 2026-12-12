#include "primitive.h"

#include "cell.h"
#include "dictionary.h"
#include "error.h"
#include "input.h"
#include "interpreter.h"
#include "mem.h"
#include "reg.h"
#include "stack.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>


constexpr uint8_t ControlStackSize = 64;
cell ControlStack[ControlStackSize] = {};
cell *CP = ControlStack;

void reset_control_stack(void) {
  CP = ControlStack;
}

uint8_t cdepth(void) {
  return CP - ControlStack;
}
static inline void cpush(cell item) {
  if (cdepth() >= ControlStackSize) {
    printf("control stack overflow\n");
    forth_throw(-22);
  }
  *CP++ = item;
}
static inline cell cpop(void) {
  if (cdepth() < 1) {
    printf("control stack underflow\n");
    forth_throw(1919810);
  }
  return *--CP;
}


void bye(void) {
  exit(0);
}

void lit(void) {
  push(*IP++);
}
void comma(void) {
  cell *entry = allot(1);
  entry[0] = pop();
}
void lparen(void) {
  slice token;
  while ((token = next_token()).len > 0) {
    if (token.len == 1 && token.adr[0] == ')')
      return;
  }
}
void lbracket(void) {
  State = Interpret;
}
void rbracket(void) {
  State = Compile;
}

void print_stack(void) {
  for (int i = 0; i < depth(); i++) {
    printf("%" PRIdPTR " ", Stack[i].num);
  }
  putchar('\n');
}
void print(void) {
  printf("%" PRIdPTR " ", pop().num);
}

static inline void nest(void) {
    if (RP >= RStack + ReturnStackSize)
        forth_throw(-5);
    RP++->ptr = IP;
}
static inline void unnest(void) {
  if (RP <= RStack) forth_throw(-6);
  IP = (--RP)->ptr;
}
void docol(void) {
  nest();
  IP = W + 1;
}
void uncol(void) {
  unnest();
}
void colon(void) {
  CompileHere = Here;
  CompileLatest = Latest;

  cell *word = Here;
  cell *oldLatest = Latest;
  slice name = next_token();
  if (name.len == 0) {
    printf("zero length name word\n");
    return;
  }
  pstring(name);
  cell *entry = allot(3);
  entry[0].ptr= oldLatest;
  entry[1].num = 0;
  entry[2].fn  = docol;
  Latest = word;
  State = Compile;
}
void semicolon(void) {
  if (cdepth() != 0) forth_throw(-22);
  //Here++->ptr = CFA(find_word(strtosli("exit")));
  compile((cell){
      .ptr = CFA(find_word(strtosli("exit")))});
  State = Interpret;
}

void branch_if_zero(void) {
  intptr_t offset = IP++->num;
  if (pop().num == 0) IP += offset;
}
void branch(void) {
  intptr_t offset = IP++->num;
  IP += offset;
}
void forth_if(void) {
  cell *entry = allot(2);
  entry[0].ptr = CFA(find_word(strtosli("0branch")));
  entry[1].num = 0;
  cpush((cell){.ptr = entry + 1});
}
void forth_then(void) {
  cell *placeholder = cpop().ptr;
  ptrdiff_t offset = Here - (placeholder + 1);
  placeholder->num = offset;
}
void forth_else(void) {
  cell *entry = allot(2);
  entry[0].ptr = CFA(find_word(strtosli("branch")));
  cell *elsePlaceholder = cpop().ptr;
  ptrdiff_t offset = Here - (elsePlaceholder+1);
  elsePlaceholder->num = offset;
  cpush((cell){.ptr = entry+1});
}

void get_xt(void) {
  slice token = next_token();
  cell *word = find_word(token);
  if (!word) undefined_word(token);
  cell *xt = CFA(word);
  push((cell){.ptr = xt});
}
void compile_xt(void) {
  slice token = next_token();
  cell *word = find_word(token);
  if (!word) undefined_word(token);
  cell *xt = CFA(word);
  compile((cell){
      .ptr = CFA(find_word(strtosli("lit")))});
  compile((cell){.ptr = xt});
}
void execute(void) {
  inner_interpreter(pop().ptr);
}
void tail_call(void) {
  cell *xt = pop().ptr;
  if (!xt || !xt->fn) {
    printf("try execute nullptr\n");
    forth_throw(364364);
  }
  if (xt->fn == docol) {
    IP = xt+1;
    //next();
  } else {
    xt->fn();
    uncol();
  }
}

block StringBuffer = {};
void include(void) {
  slice token = next_token();
  for (int i = 0; i < token.len; i++)
    StringBuffer[i] = token.adr[i];
  StringBuffer[token.len] = '\0';
  FILE *fp = open_file(StringBuffer);
  inputSource is = {
    .fp = fp, .block = InputBuffer, .cursor = IN
  };
  ipush(is);
  refill();
}

void dup(void) {
  if (depth() >= StackSize) forth_throw(-3);
  if (depth() < 1) forth_throw(-4);
  push(*(SP-1));
}
void swap(void) {
  if (depth() < 2) forth_throw(-4);
  cell a = pop();
  cell b = pop();
  push(a);
  push(b);
}
void drop(void) {
  pop();
}
void over(void) {
  if (depth() >= StackSize) forth_throw(-3);
  if (depth() < 2) forth_throw(-4);
  push(*(SP-2));
}

void add(void) {
  if (depth() < 2) forth_throw(-4);
  intptr_t a = pop().num;
  intptr_t b = pop().num;
  push((cell){.num = a + b});
}
void sub(void) {
  if (depth() < 2) forth_throw(-4);
  intptr_t minuend = pop().num;
  intptr_t subtrahend = pop().num;
  push((cell){.num = subtrahend - minuend});
}
void mul(void) {
  if (depth() < 2) forth_throw(-4);
  intptr_t a = pop().num;
  intptr_t b = pop().num;
  push((cell){.num = a * b});
}

void lt(void) {
  if (depth() < 2) forth_throw(-4);
  intptr_t r = pop().num;
  intptr_t l = pop().num;
  push ((cell){.num = (l < r)? -1: 0});
}
