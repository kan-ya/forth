#include "util.h"

slice strtosli(const char *str) {
  unsigned int len = strlen(str);
  if (len > UINT8_MAX) tls();
  return (slice){len, str};
}
void string(slice sli) {
    uint16_t bytes = sli.len+1;
    uint8_t cells=(bytes+sizeof(cell)-1)/sizeof(cell);
    if (Here+cells>Memory+MemorySize) oom();
    unsigned char *arr = (void *)Here;
    *arr++=sli.len;
    for (unsigned int i = 0; i < sli.len; i++)
        arr[i] = sli.adr[i];
    Here+=cells;
}

optionCell as_number(slice sli) {
  optionCell ret = {false, {0}};
  if (sli.len == 0) return ret;
  for (unsigned int i = 0; i < sli.len; i++) {
    if (!isdigit((unsigned char)sli.adr[i])) return ret;
    if (ckd_mul(&ret.val.val, ret.val.val, 10))
      ao();
    if (ckd_add(
          &ret.val.val,
          ret.val.val,
          sli.adr[i]-'0'))
      ao();
  }
  ret.exist = true;
  return ret;
}
