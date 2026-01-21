#include "arithmetics.h"

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int status = OK;

  int valid = s21_is_valid_decimal(value_1) && s21_is_valid_decimal(value_2);

  if (!result) return ERROR;

  *result = s21_decimal_get_0();

  if (s21_is_decimal_binary_equal_zero(value_2)) return DIV_BY_ZERO;

  if (s21_is_decimal_binary_equal_zero(value_1)) return OK;

  int sign = s21_get_sign(value_1) ^ s21_get_sign(value_2);
  int exp1 = s21_get_exp(value_1);
  int exp2 = s21_get_exp(value_2);

  value_1.bits[3] = value_2.bits[3] = 0;

  if (exp1 > exp2) {
    value_2 =
        s21_decimal_binary_mul(value_2, s21_decimal_get_ten_power(exp1 - exp2))
            .decimals[0];
  } else if (exp2 > exp1) {
    value_1 =
        s21_decimal_binary_mul(value_1, s21_decimal_get_ten_power(exp2 - exp1))
            .decimals[0];
  }

  int res_exp = exp1 - exp2;
  s21_decimal rem = value_1;
  s21_int256 quo = s21_128_to_256(s21_decimal_get_0());

  while (!s21_is_decimal_binary_equal_zero(rem) && res_exp <= DECIMAL_MAX_EXP &&
         valid) {
    s21_decimal digit_quo = s21_decimal_binary_div(rem, value_2, &rem);
    quo = s21_int256_binary_add(quo, s21_128_to_256(digit_quo));

    if (!s21_is_decimal_binary_equal_zero(rem)) {
      rem = s21_decimal_binary_mul(rem, s21_decimal_get_10()).decimals[0];
      quo = s21_decimal_binary_mul_long(quo, s21_decimal_get_10());
      res_exp++;
    }
  }

  if (!s21_is_decimal_binary_equal_zero(rem)) {
    s21_decimal rounded_rem = rem;
    s21_bankers_round(rounded_rem, &rem);
    quo = s21_int256_binary_add(quo, s21_128_to_256(rem));
  }

  if (!s21_is_valid_decimal(quo.decimals[0]) ||
      !s21_is_decimal_binary_equal_zero(quo.decimals[1]) ||
      res_exp > DECIMAL_MAX_EXP) {
    status = sign ? TOO_SMALL : TOO_BIG;
  } else {
    *result = quo.decimals[0];
    s21_set_sign(result, sign);
    s21_set_exp(result, res_exp);
    *result = s21_remove_trailing_zero(*result);
  }

  return status;
}