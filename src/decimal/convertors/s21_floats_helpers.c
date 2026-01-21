#include "s21_floats.h"

int s21_get_float_sign(float src) { return *(int*)&src >> 31; }
int s21_get_float_exp(float src) {
  return ((*(int*)&src & ~0x80000000) >> 23) - 127;
}

void s21_process_float_mantissa(float_bits mant, int exp, s21_decimal* dst) {
  dst->bits[exp / 32] |= 1 << (exp % 32);

  int current_bit = exp - 1;
  for (int mantissa_bit = 22; mantissa_bit >= 0;
       mantissa_bit--, current_bit--) {
    if ((mant.ui >> mantissa_bit) & 1)
      dst->bits[current_bit / 32] |= 1 << (current_bit % 32);
  }
}