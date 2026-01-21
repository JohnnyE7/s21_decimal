#include "s21_floats.h"

int s21_from_decimal_to_float(s21_decimal src, float* dst) {
  if (dst == NULL) {
    return CONVERSION_ERROR;
  }

  int result = CONVERSION_OK;
  *dst = 0.0f;

  long double temp = 0.0;
  for (int i = 0; i < 3; i++) {
    temp += src.bits[i] * powl(2.0, 32.0 * i);
  }

  int sign = s21_get_sign(src);
  int scale = s21_get_exp(src);

  if (scale > 28) {
    result = CONVERSION_ERROR;
  } else {
    temp *= powl(10.0, -scale);

    if (sign) {
      temp = -temp;
    }

    if (isinf(temp) || isnan(temp) || fabsl(temp) > MAX_FLOAT_TO_CONVERT ||
        (fabsl(temp) < MIN_FLOAT_TO_CONVERT && fabsl(temp) != 0.0)) {
      result = CONVERSION_ERROR;
      *dst = 0.0f;
    } else {
      *dst = (float)temp;
    }
  }

  return result;
}
