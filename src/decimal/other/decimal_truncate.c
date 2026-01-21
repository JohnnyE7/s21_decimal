#include "other.h"

int s21_truncate(s21_decimal value, s21_decimal* result) {
  if (!result) return STATUS_ERROR;

  *result = s21_decimal_get_0();

  if (!s21_is_valid_decimal(value)) {
    return STATUS_ERROR;
  }

  int power = s21_get_exp(value);
  s21_decimal tmp = value;

  s21_null_service_bits(&tmp);

  s21_decimal rem = s21_decimal_get_0();
  tmp = s21_decimal_binary_div(tmp, s21_decimal_get_ten_power(power), &rem);

  if (s21_get_sign(value)) {
    s21_set_sign(&tmp, 1);
  }

  *result = tmp;

  return STATUS_OK;
}
