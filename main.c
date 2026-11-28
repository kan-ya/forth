#include "dictionary.h"
#include "primitive.h"
#include "reg_and_stack.h"
#include "type.h"
#include "util.h"

cell *SP=Stack,   Stack[StackSize]={},
     *RP=RStack, RStack[RStackSize]={};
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
          Here++->ptr=CFA(word);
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


int main(void) {
  Input = ": foo 123 ; immediate foo";
  primitive_word("lit", literal);
  primitive_word("exit", uncol);
  primitive_word(".", print);
  primitive_word(":", colon);
  primitive_word(";", semicolon);
  immediate();
  primitive_word("immediate", immediate);
  outer_interpreter();
  return 0;
}
