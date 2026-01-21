#include <sys/types.h>

#include "binary.h"

#define N_BIT(n) (1U << n)

int s21_insert_bit(int x, int index, int bit) {
  return (x & ~N_BIT(index)) | (bit << index);
}

int s21_get_bit(int x, int index) { return !!(x & N_BIT(index)); }

int s21_decimal_binary_clz(s21_decimal x) {
  int res = 0;
  int i = MAX_BITS / MAX_BLOCK_BITS - 1;
  int done = 0;
  while (i >= 0 && !done) {
    res += x.bits[i] ? __builtin_clz(x.bits[i]) : MAX_BLOCK_BITS;
    if (x.bits[i]) done = 1;
    i--;
  }

  return res;
}
