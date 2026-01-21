#include "binary.h"

s21_decimal s21_decimal_binary_add(s21_decimal value_1, s21_decimal value_2) {
  s21_decimal res = value_1;
  s21_decimal tmp = value_2;
  while (!s21_is_decimal_binary_equal_zero(tmp)) {
    s21_decimal overflow = s21_decimal_and(res, tmp);
    res = s21_decimal_xor(res, tmp);
    tmp = s21_decimal_shift(overflow, -1);
  }
  return res;
}

s21_int256 s21_int256_binary_add(s21_int256 value_1l, s21_int256 value_2l) {
  s21_int256 res = value_1l;
  s21_int256 tmp = value_2l;

  while (!s21_is_decimal_binary_equal_zero(tmp.decimals[0]) ||
         !s21_is_decimal_binary_equal_zero(tmp.decimals[1])) {
    s21_int256 overflow = {0};
    overflow.decimals[0] = s21_decimal_and(res.decimals[0], tmp.decimals[0]);
    overflow.decimals[1] = s21_decimal_and(res.decimals[1], tmp.decimals[1]);
    res.decimals[0] = s21_decimal_xor(res.decimals[0], tmp.decimals[0]);
    res.decimals[1] = s21_decimal_xor(res.decimals[1], tmp.decimals[1]);
    tmp = s21_int256_shift(overflow, -1);
  }

  return res;
}