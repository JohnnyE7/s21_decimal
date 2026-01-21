#include "s21_floats.h"

int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  int return_value = CONVERSION_OK;

  if (!dst) {
    return CONVERSION_ERROR;
  }

  s21_decimal zero = s21_decimal_get_0();
  long double val = fabsl((long double)src);
  memset(dst, 0, sizeof(s21_decimal));
  int sign = s21_get_float_sign(src);
  int exp = s21_get_float_exp(src);

  if (isinf(src) || isnan(src) || fabs(src) > MAX_FLOAT_TO_CONVERT) {
    return_value = CONVERSION_ERROR;
  } else if (fabs(src) < MIN_FLOAT_TO_CONVERT && val != 0.0) {
    return_value = CONVERSION_ERROR;
    *dst = zero;
  } else if (src == 0.0f) {
    *dst = zero;
  } else {
    double temp = (double)fabs(src);
    int scale = 0;

    for (; scale < 28 && (int)temp / (int)pow(2, 21) == 0;
         temp *= 10, scale++) {
    }
    temp = round(temp);

    if (scale <= 28 && (exp > -94 && exp < 96)) {
      float_bits mant = {0};
      temp = (float)temp;
      for (; fmod(temp, 10) == 0 && scale > 0; scale--, temp /= 10) {
      }
      mant.fl = temp;

      exp = s21_get_float_exp(mant.fl);
      s21_process_float_mantissa(mant, exp, dst);

      s21_set_exp(dst, scale);
      s21_set_sign(dst, sign);
    }
  }

  return return_value;
}
