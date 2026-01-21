#ifndef S21_DECIMAL_COMPARISON_H_
#define S21_DECIMAL_COMPARISON_H_

#include "../binary/binary.h"
#include "../types.h"
#include "../utils/utils.h"

int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);

#define COMPARISON_FALSE 0
#define COMPARISON_TRUE 1

int s21_is_decimal_equal_zero(s21_decimal value);

// forward declaration of other.h functions
s21_level_result s21_decimal_leveling(s21_decimal value1, s21_decimal value2);
s21_decimal s21_remove_trailing_zero(s21_decimal value);

#endif