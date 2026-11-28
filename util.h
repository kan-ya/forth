#pragma once

#include "dictionary.h"
#include "error.h"
#include "type.h"
#include "reg_and_stack.h"

#include <ctype.h>
#include <limits.h>
#include <stdckdint.h>
#include <stdint.h>
#include <string.h>

slice strtosli(const char *str);
void string(slice sli);

optionCell as_number(slice sli);
