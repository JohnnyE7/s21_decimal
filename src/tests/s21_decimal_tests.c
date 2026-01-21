#include "s21_decimal_tests.h"

int main() {
  int failed_count = 0;

  failed_count += test_decimal_binary();
  failed_count += test_s21_arithmetics();
  failed_count += test_s21_comparison();
  failed_count += test_s21_other();
  failed_count += test_s21_is_less();
  failed_count += test_comparison_functions();
  failed_count += test_s21_convertors();

  printf("TOTAL FAILED: %d\n\n\n", failed_count);

  return 0;
}