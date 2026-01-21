#include "convertors.h"

int s21_from_decimal_to_int(s21_decimal src, int* dst) {
  int status = ERROR;
  if (dst) {
    status = OK;
    *dst = 0;

    int pwr = s21_get_exp(src);
    int sign = s21_get_sign(src);
    src.bits[3] = 0;
    s21_decimal tens_pwr = s21_decimal_get_ten_power(pwr);
    s21_decimal rem = {0};

    s21_decimal res = s21_decimal_binary_div(src, tens_pwr, &rem);

    if (res.bits[1] != 0 || res.bits[2] != 0 ||
        s21_get_bit(res.bits[0], MAX_BLOCK_BITS - 1))
      status = ERROR;
    else
      *dst = res.bits[0] * (sign ? -1 : 1);
  }
  return status;
}