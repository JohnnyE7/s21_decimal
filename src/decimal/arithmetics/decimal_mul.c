#include "arithmetics.h"

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int status = OK;

  if (!result) {
    status = ERROR;
  } else {
    *result = s21_decimal_get_0();

    int sign = s21_get_sign(value_1) ^ s21_get_sign(value_2);
    int scale = s21_get_exp(value_1) + s21_get_exp(value_2);

    if (scale < 0 || scale > 28) {
      status = sign ? TOO_SMALL : TOO_BIG;
    }

    value_1.bits[3] = 0;
    value_2.bits[3] = 0;

    if (s21_is_decimal_binary_equal_zero(value_1) ||
        s21_is_decimal_binary_equal_zero(value_2)) {
    } else {
      s21_int256 wide = s21_decimal_binary_mul(value_1, value_2);

      reduce_scale_with_rounding(&wide, &scale);

      if (!s21_is_decimal_binary_equal_zero(wide.decimals[1])) {
        status = sign ? TOO_SMALL : TOO_BIG;
      } else {
        *result = wide.decimals[0];

        s21_set_sign(result, sign);
        s21_set_exp(result, scale);

        *result = s21_remove_trailing_zero(*result);
      }
    }
  }

  return status;
}
