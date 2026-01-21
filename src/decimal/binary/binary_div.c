#include "binary.h"

s21_decimal s21_decimal_binary_div(s21_decimal value_1, s21_decimal value_2,
                                   s21_decimal* remainder) {
  s21_decimal quo = s21_decimal_get_0();
  s21_decimal rem = s21_decimal_get_0();

  if (s21_is_decimal_binary_equal_zero(value_1)) {
    quo = s21_decimal_get_0();
    rem = s21_decimal_get_0();
  } else if (s21_decimal_binary_compare(value_1, value_2) == -1) {
    rem = value_1;
    quo = s21_decimal_get_0();
  } else {
    for (int i = MAX_BITS - 1; i >= 0; i--) {
      rem = s21_decimal_shift(rem, -1);
      s21_decimal tmp =
          s21_decimal_and(s21_decimal_shift(value_1, i), s21_decimal_get_1());
      rem = s21_decimal_or(rem, tmp);

      if (s21_decimal_binary_compare(rem, value_2) >= 0) {
        rem = s21_decimal_binary_sub(rem, value_2);
        quo = s21_decimal_or(quo, s21_decimal_shift(s21_decimal_get_1(), -i));
      }
    }
  }

  *remainder = rem;
  // int a = 1 % 69739;
  return quo;
}
