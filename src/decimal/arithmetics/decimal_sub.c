#include "arithmetics.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  s21_decimal inverted_v2 = s21_decimal_get_0();
  s21_negate(value_2, &inverted_v2);
  return s21_add(value_1, inverted_v2, result);
}
