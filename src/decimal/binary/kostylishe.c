#include "binary.h"

int s21_int256_div10(s21_int256* num, int* remainder) {
  unsigned long long carry = 0;

  for (int i = 1; i >= 0; i--) {
    unsigned long long high = ((unsigned long long)carry << 32) |
                              (unsigned long long)num->decimals[i].bits[2];
    num->decimals[i].bits[2] = (uint32_t)(high / 10);
    carry = high % 10;

    unsigned long long mid = ((unsigned long long)carry << 32) |
                             (unsigned long long)num->decimals[i].bits[1];
    num->decimals[i].bits[1] = (uint32_t)(mid / 10);
    carry = mid % 10;

    unsigned long long low = ((unsigned long long)carry << 32) |
                             (unsigned long long)num->decimals[i].bits[0];
    num->decimals[i].bits[0] = (uint32_t)(low / 10);
    carry = low % 10;
  }

  *remainder = (int)carry;
  return 0;
}

void reduce_scale_with_rounding(s21_int256* num, int* scale) {
  while (*scale > DECIMAL_MAX_EXP) {
    int rem = 0;
    s21_int256_div10(num, &rem);

    int last_digit = num->decimals[0].bits[0] % 10;
    int round_up = (rem > 5) || (rem == 5 && (last_digit & 1));

    if (round_up) {
      s21_int256 one = {0};
      one.decimals[0].bits[0] = 1;
      *num = s21_int256_binary_add(*num, one);
    }

    (*scale)--;
  }
}
