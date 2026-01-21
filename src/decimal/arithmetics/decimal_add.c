#include "arithmetics.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  s21_level_result lvl = s21_decimal_leveling(value_1, value_2);
  s21_int256 res256 = {0};
  int status = OK;
  int res_sign = 0;

  if (lvl.sign_a == lvl.sign_b) {
    res256 = s21_int256_binary_add(lvl.a, lvl.b);
    res_sign = lvl.sign_a;
  } else {
    int cmp = s21_int256_binary_compare(lvl.a, lvl.b);
    if (cmp >= 0) {
      res256 = s21_int256_binary_sub(lvl.a, lvl.b);
      res_sign = lvl.sign_a;
    } else {
      res256 = s21_int256_binary_sub(lvl.b, lvl.a);
      res_sign = lvl.sign_b;
    }
  }

  if (!s21_is_valid_decimal(res256.decimals[0])) {
    status = res_sign ? TOO_SMALL : TOO_BIG;
  }

  *result = s21_256_to_128(res256);

  s21_set_exp(result, lvl.exp);
  s21_set_sign(result, res_sign);
  s21_remove_trailing_zero(*result);

  return status;
}
