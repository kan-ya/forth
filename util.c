#include "util.h"

#include "dictionary.h"
#include "error.h"
#include "primitive.h"
#include "reg_and_stack.h"

#include <ctype.h>
#include <limits.h>
#include <stdckdint.h>
#include <stdint.h>
#include <string.h>

slice strtosli(const char *str) {
  unsigned int len = strlen(str);
  if (len > UINT8_MAX) tls();
  return (slice){len, str};
}
void string(slice sli) {
    uint16_t bytes = sli.len+1;
    uint8_t cells=(bytes+sizeof(cell)-1)/sizeof(cell);
    //if (Here+cells>Memory+MemorySize) oom();
    unsigned char *arr
      = (unsigned char *)allot(cells);
    //unsigned char *arr = (void *)Here;
    *arr++=sli.len;
    for (unsigned int i = 0; i < sli.len; i++)
        arr[i] = sli.adr[i];
    //Here+=cells;
}

optionCell as_number(slice sli) {
  optionCell ret = {false, {0}};
  if (!sli.adr || sli.len == 0) return ret;
  bool neg = false;
  if (sli.adr[0] == '-' || sli.adr[0] == '+') {
    neg = (sli.adr[0] == '-');
    sli.adr++;
    sli.len--;
  }
  if (sli.len == 0) return ret;
  for (unsigned int i = 0; i < sli.len; i++) {
    if (!isdigit((unsigned char)sli.adr[i])) return ret;
    if (neg) {
      if (ckd_mul(&ret.val.val, ret.val.val, 10))
        ao();
      if (ckd_sub(
            &ret.val.val,
            ret.val.val,
            sli.adr[i]-'0'))
        ao();
    } else {
      if (ckd_mul(&ret.val.val, ret.val.val, 10))
        ao();
      if (ckd_add(
            &ret.val.val,
            ret.val.val,
            sli.adr[i]-'0'))
        ao();
    }
  }
  ret.exist = true;
  return ret;
}
