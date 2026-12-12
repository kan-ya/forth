#include "interpreter.h"

#include "dictionary.h"
#include "error.h"
#include "input.h"
#include "mem.h"
#include "primitive.h"
#include "reg.h"
#include "stack.h"

#include <ctype.h>
#include <stdckdint.h>
#include <stdio.h>


interpreterState State = Interpret;

cell *CompileHere = nullptr;
cell *CompileLatest = nullptr;


void abort_definition(void) {
  Here = CompileHere;
  Latest = CompileLatest;
  State = Interpret;
}
static void recover(void) {
    fprintf(stderr, "error %d\n", error_code);
    SP = Stack;
    RP = RStack;
    IP = nullptr;
    if (State == Compile)
      abort_definition();
    while (idepth() > 0) close_source();
    IN = 0;
    InputBuffer[0] = '\0';
    reset_control_stack();
}

void run(void) {
  if (setjmp(abort_point)) recover();
  outer_interpreter();
}


void arithmetic_overflow(void) {
  printf("arithmetic overflow\n");
  return;
}
optionInt as_number(slice sli) {
  optionInt ret = {false, 0};
  if (!sli.adr || sli.len == 0) return ret;
  bool neg = false;
  if (sli.adr[0] == '-' || sli.adr[0] == '+') {
    neg = (sli.adr[0] == '-');
    sli.adr++;
    sli.len--;
  }
  if (sli.len == 0) return ret;
  for (unsigned int i = 0; i < sli.len; i++) {
    if (!isdigit((unsigned char)sli.adr[i]))
      return ret;
    if (neg) {
      if (ckd_mul(&ret.val, ret.val, 10))
        arithmetic_overflow();
      if (ckd_sub(
            &ret.val,
            ret.val,
            sli.adr[i]-'0'))
        arithmetic_overflow();
    } else {
      if (ckd_mul(&ret.val, ret.val, 10))
        arithmetic_overflow();
      if (ckd_add(
            &ret.val,
            ret.val,
            sli.adr[i]-'0'))
        arithmetic_overflow();
    }
  }
  ret.exist = true;
  return ret;
}

void inner_interpreter(cell *xt) {
  if (!xt || !xt->fn) return;
  cell *baseRP = RP;
  W = xt;
  W->fn();
  while (RP > baseRP) next();
}

void outer_interpreter(void) {
  slice token;
  cell *word;
  optionInt num;

  for (;;) {
    if (idepth() > 0) {
      if (!refill()) {
        close_source();
        continue;
      }
      inputSource src = itop();
      if (src.fp == nullptr ||
          src.cursor >= BlockSize)
        ipop();
    } else {
      if (!fgets(InputBuffer, BlockSize, stdin))
        return;
      IN = 0;
    }

    while ((token = next_token()).len > 0 &&
        IN <= BlockSize) {
      switch (State) {
        case Interpret:
          if ((word = find_word(token))) {
            if (flag(word)->num & CompileOnly) {
              printf("compile only word \"");
              printslice(token);
              printf("\"\n");
              forth_throw(-14);
              break;
            } else {
              inner_interpreter(CFA(word));
              continue;
            }
          }
          if ((num = as_number(token)).exist) {
            push((cell){.num=num.val});
            continue;
          }
          undefined_word(token);
          break;
        case Compile:
          if ((word = find_word(token))) {
            if (flag(word)->num & Immediate) {
              inner_interpreter(CFA(word));
            } else {
              compile((cell){.ptr = CFA(word)});
            }
            continue;
          }
          if ((num = as_number(token)).exist) {
            compile((cell){.ptr
                = CFA(find_word(strtosli("lit")))});
            compile((cell){.num = num.val});
            continue;
          }
          undefined_word(token);
      }
    }
  }
}
