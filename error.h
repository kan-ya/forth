#pragma once

#include <setjmp.h>

extern jmp_buf abort_point;
extern int error_code;

[[noreturn]] void forth_throw(int code);
