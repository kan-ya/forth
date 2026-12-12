#include "error.h"

#include "input.h"
#include "interpreter.h"
#include "stack.h"

#include <stdio.h>


jmp_buf abort_point;
int error_code;

[[noreturn]] void forth_throw(int code) {
    error_code = code;
    longjmp(abort_point, 1);
}
