#include "other.h"

int s21_negate(s21_decimal value, s21_decimal* result) {
  int status = STATUS_ERROR;
  int sign = s21_get_sign(value);
  if (result) {
    *result = value;
    s21_set_sign(result, !sign);
    status = STATUS_OK;
  }
  return status;
}
