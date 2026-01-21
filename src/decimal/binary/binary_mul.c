#include "binary.h"

s21_int256 s21_decimal_binary_mul(s21_decimal a, s21_decimal b) {
  s21_int256 result = {0};
  s21_int256 temp = s21_128_to_256(a);

  for (int i = 0; i < MAX_BITS; i++) {
    if (s21_get_bit(b.bits[i / 32], i % 32)) {
      result = s21_int256_binary_add(result, temp);
    }
    temp = s21_int256_shift(temp, -1);
  }

  return result;
}

s21_int256 s21_decimal_binary_mul_long(s21_int256 a, s21_decimal b) {
  s21_int256 result = {0};
  s21_int256 temp = a;

  for (int i = 0; i < MAX_BITS; i++) {
    if (s21_get_bit(b.bits[i / 32], i % 32)) {
      result = s21_int256_binary_add(result, temp);
    }
    temp = s21_int256_shift(temp, -1);
  }

  return result;
}