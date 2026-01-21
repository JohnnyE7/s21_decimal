#include "other.h"

int s21_floor(s21_decimal value, s21_decimal* result) {
  int status = STATUS_ERROR;

  if (s21_is_valid_decimal(value)) {
    s21_decimal truncated = {0};
    s21_decimal one = s21_decimal_get_1();

    s21_truncate(value, &truncated);

    int sign = s21_get_sign(value);

    if (sign == 0) {
      *result = truncated;
    } else {
      if (!s21_is_equal(value, truncated)) {
        *result = s21_decimal_binary_add(truncated, one);
        s21_set_sign(result, 1);
      } else {
        *result = truncated;
      }
    }

    status = STATUS_OK;
  }

  return status;
}