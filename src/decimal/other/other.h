#ifndef S21_DECIMAL_OTHER_H_
#define S21_DECIMAL_OTHER_H_

#include <stdlib.h>

#include "../binary/binary.h"
#include "../comparison/comparison.h"
#include "../types.h"
#include "../utils/utils.h"

int s21_floor(s21_decimal value, s21_decimal* result);
int s21_round(s21_decimal value, s21_decimal* result);
int s21_truncate(s21_decimal value, s21_decimal* result);
int s21_negate(s21_decimal value, s21_decimal* result);

int s21_bankers_round(s21_decimal value, s21_decimal* result);
int s21_is_even_decimal(s21_decimal value);

s21_level_result s21_decimal_leveling(s21_decimal v1, s21_decimal v2);
s21_decimal s21_remove_trailing_zero(s21_decimal value);

typedef enum other_status {
  STATUS_OK,
  STATUS_ERROR
} other_status;  // error codes for other functions

typedef enum even_status {
  ODD,
  EVEN
} even_status;  // statuses for is_even func

#endif  // S21_DECIMAL_OTHER_H_