#include "other.h"

int s21_bankers_round(s21_decimal value, s21_decimal* result) {
  int status = STATUS_ERROR;

  if (s21_is_valid_decimal(value)) {
    int sign = s21_get_sign(value);
    int exp = s21_get_exp(value);

    s21_decimal abs_value;
    s21_decimal truncated;
    s21_decimal abs_truncated;
    s21_decimal abs_truncated_scaled;
    s21_decimal fraction;

    s21_decimal zero_five = s21_decimal_get_0_5();         // 0.5
    s21_decimal one = s21_decimal_get_1();                 // 1
    s21_decimal ten_pow = s21_decimal_get_ten_power(exp);  // 10^exp

    abs_value = value;
    s21_set_sign(&abs_value, 0);

    s21_truncate(abs_value, &truncated);
    abs_truncated = truncated;

    abs_truncated_scaled =
        s21_decimal_binary_mul(abs_truncated, ten_pow).decimals[0];
    s21_set_exp(&abs_truncated_scaled, exp);

    fraction = s21_decimal_binary_sub(abs_value, abs_truncated_scaled);
    s21_set_exp(&fraction, exp);

    if (s21_is_less(fraction, zero_five) ||
        (s21_is_equal(fraction, zero_five) &&
         s21_is_even_decimal(abs_truncated))) {
      *result = abs_truncated;
    } else {
      *result = s21_decimal_binary_add(abs_truncated, one);
    }

    s21_set_sign(result, sign);
    s21_set_exp(result, 0);

    status = STATUS_OK;
  }

  return status;
}
