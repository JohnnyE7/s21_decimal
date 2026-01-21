#include "binary.h"

s21_decimal s21_decimal_binary_sub(s21_decimal value1, s21_decimal value2) {
  value2 = s21_decimal_not(value2);
  value2 = s21_decimal_binary_add(value2, s21_decimal_get_1());
  return s21_decimal_binary_add(value1, value2);
}

s21_int256 s21_int256_binary_sub(s21_int256 value1, s21_int256 value2) {
  value2.decimals[0] = s21_decimal_not(value2.decimals[0]);
  value2.decimals[1] = s21_decimal_not(value2.decimals[1]);
  value2 = s21_int256_binary_add(value2, s21_128_to_256(s21_decimal_get_1()));
  return s21_int256_binary_add(value1, value2);
}
