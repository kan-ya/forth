#include "cell.h"
#include "dictionary.h"
#include "error.h"
#include "input.h"
#include "interpreter.h"
#include "mem.h"
#include "primitive.h"
#include "reg.h"
#include "slice.h"
#include "stack.h"

#include <stdint.h>


cell *IP = nullptr, *W = nullptr;
cell *Here = Memory;
cell *Latest = nullptr;

int main(int argc, char *argv[]) {
  printf("argc: %d\n", argc);
  for (int i = 0; i < argc; i++) {
    printf("%d: %s\n", i, argv[i]);
  }

  primitive_word("bye", bye);
  primitive_word(".s", print_stack);

  primitive_word("lit", lit);
  compile_only();
  primitive_word("exit", uncol);
  primitive_word(".", print);
  primitive_word(",", comma);
  primitive_word("(", lparen);
  immediate();
  primitive_word("[", lbracket);
  immediate();
  primitive_word("]", rbracket);
  immediate();
  primitive_word(":", colon);
  primitive_word(";", semicolon);
  immediate();
  primitive_word("immediate", immediate);
  primitive_word("branch", branch);
  primitive_word("0branch", branch_if_zero);
  primitive_word("if", forth_if);
  immediate(); compile_only();
  primitive_word("then", forth_then);
  immediate(); compile_only();
  primitive_word("else", forth_else);
  immediate(); compile_only();

  primitive_word("'", get_xt);
  primitive_word("[']", compile_xt);
  immediate(); compile_only();
  primitive_word("execute", execute);
  primitive_word("tail-call", tail_call);

  primitive_word("include", include);

  primitive_word("dup", dup);
  primitive_word("swap", swap);
  primitive_word("drop", drop);
  primitive_word("over", over);

  primitive_word("+", add);
  primitive_word("-", sub);
  primitive_word("*", mul);

  primitive_word("<", lt);

  run();
  return 0;
}
