#include "other.h"

s21_decimal s21_remove_trailing_zero(s21_decimal value) {
  s21_decimal tmp = value;
  s21_decimal ten = s21_decimal_get_10();
  int exp = s21_get_exp(tmp);
  int sign = s21_get_sign(tmp);
  tmp.bits[3] = 0;

  s21_decimal rem = {0};
  while (s21_is_decimal_binary_equal_zero(rem) && exp > 0) {
    tmp = s21_decimal_binary_div(tmp, ten, &rem);
    exp--;
  }

  if (!s21_is_decimal_binary_equal_zero(rem)) {
    exp++;
    tmp = s21_decimal_binary_mul(tmp, ten).decimals[0];
    tmp = s21_decimal_binary_add(tmp, rem);
  }

  s21_set_exp(&tmp, exp);
  s21_set_sign(&tmp, sign);

  return tmp;
}