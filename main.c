#include "dictionary.h"
#include "primitive.h"
#include "reg_and_stack.h"
#include "type.h"
#include "util.h"

#include <stdio.h>

cell *SP=Stack,   Stack[StackSize]={},
     *RP=RStack, RStack[RStackSize]={},
     *CP=CStack, CStack[CStackSize]={};
cell *IP=nullptr, *W=nullptr;
cell Memory[MemorySize]={};
cell *Here=Memory, *Latest=nullptr;
interpreterState State = Interpret;
const char *Input;

/*
void execute(cell xt) {
  if (!xt.fn) return;
  xt.fn();
}
*/
void inner_interpreter(cell *xt) {
  if (!xt || !xt->fn) {
    printf("try execute nullptr");
    exit(1);
  }
  cell *baseRP = RP;
  W = xt;
  W->fn();
  while (RP > baseRP) next();
}

void outer_interpreter(void) {
  if (!Input) return;
  slice token;
  cell *word;
  optionCell number;
  while (*Input != '\0') {
    token = next_token(&Input);
    if (token.len == 0) return;
    switch (State) {
      case Interpret:
        if ((word=find_word(token))) {
          inner_interpreter(CFA(word));
          break;
        }
        if ((number=as_number(token)).exist) {
          push(number.val);
          break;
        }
        word_not_found(token);
        return;
      case Compile:
        if ((word=find_word(token))) {
          if (flag(word)->val) {
            inner_interpreter(CFA(word));
            break;
          }
          //Here++->ptr=CFA(word);
          *allot(1) = (cell){.ptr = CFA(word)};
          break;
        }
        if ((number=as_number(token)).exist) {
          Here++->ptr
            =CFA(find_word((slice){3,"lit"}));
          *Here++=number.val;
          break;
        }
        word_not_found(token);
        return;
      default:
        printf("invalid interpreter state\n");
        return;
    }
  }
}

fn execute;
void execute(void) {
  cell *xt = pop().ptr;
  inner_interpreter(xt);
}


int main(void) {
  primitive_word("lit", lit);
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
  immediate();
  primitive_word("then", forth_then);
  immediate();
  primitive_word("else", forth_else);
  immediate();
  primitive_word("'", get_xt);
  immediate();
  primitive_word("execute", execute);
  primitive_word("tail-call", tail_call);
  primitive_word(".s", display_stack);
  primitive_word("depth", depth);
  primitive_word("dup", dup);
  primitive_word("drop", drop);
  primitive_word("swap", swap);
  primitive_word("over", over);
  primitive_word("+", add);
  primitive_word("-", sub);
  primitive_word("*", mul);
  primitive_word("/", divi);
  primitive_word("0=", is_zero);
  primitive_word("invert", invert);
  primitive_word("and", and);
  primitive_word("or", or);
  primitive_word("xor", xor);
  primitive_word("<", lt);
  primitive_word("<=", lte);

  Input = 
    // ( tail-call [ ' lit , ' word , ] )
    ": fact ( n acc -- n-1 acc*n | acc ) "
    "   over 1 <= if "
    "      swap drop "
    "   else "
    "      over *  swap 1 - swap "
    "      [ ' lit , ' fact , ] tail-call "
    "   then ; "
    "5 1 fact . ";
  outer_interpreter();
  return 0;
}
