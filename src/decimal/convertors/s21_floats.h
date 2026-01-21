#ifndef S21_FLOATS_H_
#define S21_FLOATS_H_

#include <float.h>
#include <math.h>

#include "convertors.h"

typedef union float_bits {
  float fl;
  unsigned int ui;
} float_bits;

typedef enum conversion_status {
  CONVERSION_OK,
  CONVERSION_ERROR
} conversion_status;

#define MAX_FLOAT_TO_CONVERT 79228157791897854723898736640.0f
#define MIN_FLOAT_TO_CONVERT 1e-28

int s21_get_float_sign(float src);
int s21_get_float_exp(float src);

void s21_process_float_mantissa(float_bits mant, int exp, s21_decimal* dst);

#endif