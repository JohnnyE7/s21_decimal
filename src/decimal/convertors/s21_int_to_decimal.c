#include "convertors.h"

int s21_from_int_to_decimal(int src, s21_decimal* dst) {
  int status = ERROR;
  if (dst) {
    *dst = s21_decimal_get_0();
    int sign = src < 0;
    if (src != INT_MIN) {
      src *= (sign ? -1 : 1);
      dst->bits[0] = src;
    } else
      dst->bits[0] = INT_MIN;
    s21_set_sign(dst, sign);
    status = OK;
  }
  return status;
}