#include "other.h"

int s21_is_even_decimal(s21_decimal value) {
  int status = ODD;

  s21_decimal rem;
  s21_decimal zero = s21_decimal_get_0();
  s21_decimal two = s21_decimal_get_2();

  s21_set_sign(&value, 0);
  s21_set_exp(&value, 0);

  s21_decimal_binary_div(value, two, &rem);

  if (s21_is_equal(rem, zero)) {
    status = EVEN;
  }

  return status;
}
