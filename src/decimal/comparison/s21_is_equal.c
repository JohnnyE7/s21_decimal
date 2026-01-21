#include "comparison.h"

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  int res = 0;
  s21_level_result result = s21_decimal_leveling(value_1, value_2);
  s21_int256 resL = s21_int256_binary_sub(result.a, result.b);
  res = s21_is_decimal_binary_equal_zero(resL.decimals[0]);
  return res;
}

int s21_is_decimal_equal_zero(s21_decimal value) {
  return !(value.bits[0] | value.bits[1] | value.bits[2]);
}