#include "../s21_decimal_tests.h"

START_TEST(test_less_zero_vs_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less(a, b), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_less_plus_zero_vs_minus_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_is_less(a, b), COMPARISON_FALSE);
  ck_assert_int_eq(s21_is_less(b, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_less_positive_vs_positive) {
  s21_decimal a = {{3, 0, 0, 0}};
  s21_decimal b = {{7, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_less(b, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_less_negative_vs_negative) {
  s21_decimal a = {{2, 0, 0, 0x80000000}};
  s21_decimal b = {{5, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_is_less(a, b), COMPARISON_FALSE);
  ck_assert_int_eq(s21_is_less(b, a), COMPARISON_TRUE);
}
END_TEST

START_TEST(test_greater_positive) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_greater(b, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_greater_negative) {
  s21_decimal a = {{5, 0, 0, 0x80000000}};
  s21_decimal b = {{10, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_is_greater(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_greater(b, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_greater_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(a, b), COMPARISON_FALSE);
  ck_assert_int_eq(s21_is_greater(b, a), COMPARISON_TRUE);
}
END_TEST

START_TEST(test_less_or_equal_equal) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less_or_equal(a, b), COMPARISON_TRUE);
}
END_TEST

START_TEST(test_less_or_equal_less) {
  s21_decimal a = {{3, 0, 0, 0}};
  s21_decimal b = {{7, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less_or_equal(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_less_or_equal(b, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_less_or_equal_negative) {
  s21_decimal a = {{7, 0, 0, 0x80000000}};
  s21_decimal b = {{3, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_is_less_or_equal(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_less_or_equal(b, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_greater_or_equal_equal) {
  s21_decimal a = {{8, 0, 0, 0}};
  s21_decimal b = {{8, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), COMPARISON_TRUE);
}
END_TEST

START_TEST(test_greater_or_equal_greater) {
  s21_decimal a = {{9, 0, 0, 0}};
  s21_decimal b = {{4, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_greater_or_equal(b, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_greater_or_equal_negative) {
  s21_decimal a = {{2, 0, 0, 0x80000000}};
  s21_decimal b = {{6, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_greater_or_equal(b, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_equal_positive) {
  s21_decimal a = {{15, 0, 0, 0}};
  s21_decimal b = {{15, 0, 0, 0}};
  ck_assert_int_eq(s21_is_equal(a, b), COMPARISON_TRUE);
}
END_TEST

START_TEST(test_equal_negative) {
  s21_decimal a = {{20, 0, 0, 0x80000000}};
  s21_decimal b = {{20, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_is_equal(a, b), COMPARISON_TRUE);
}
END_TEST

START_TEST(test_equal_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_is_equal(a, b), COMPARISON_TRUE);
}
END_TEST

START_TEST(test_equal_not_equal) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{6, 0, 0, 0}};
  ck_assert_int_eq(s21_is_equal(a, b), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_not_equal_positive) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{11, 0, 0, 0}};
  ck_assert_int_eq(s21_is_not_equal(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_not_equal(a, a), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_not_equal_different_sign) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_is_not_equal(a, b), COMPARISON_TRUE);
}
END_TEST

START_TEST(test_not_equal_same_value) {
  s21_decimal a = {{7, 0, 0, 0}};
  s21_decimal b = {{7, 0, 0, 0}};
  ck_assert_int_eq(s21_is_not_equal(a, b), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_complex_different_scales) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};   // 1.23
  s21_decimal b = {{1230, 0, 0, 0x00030000}};  // 1.230
  ck_assert_int_eq(s21_is_equal(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_less(a, b), COMPARISON_FALSE);
  ck_assert_int_eq(s21_is_greater(a, b), COMPARISON_FALSE);
}
END_TEST

START_TEST(test_complex_large_numbers) {
  s21_decimal a = {{0x11111111, 0x22222222, 0x0, 0}};
  s21_decimal b = {{0x11111111, 0x22222223, 0x0, 0}};
  ck_assert_int_eq(s21_is_less(a, b), COMPARISON_TRUE);
  ck_assert_int_eq(s21_is_greater(a, b), COMPARISON_FALSE);
  ck_assert_int_eq(s21_is_equal(a, b), COMPARISON_FALSE);
  ck_assert_int_eq(s21_is_not_equal(a, b), COMPARISON_TRUE);
}
END_TEST

int test_comparison_functions(void) {
  Suite* s = suite_create("Comparison Functions");
  TCase* tc = tcase_create("Core");
  SRunner* sr = srunner_create(s);
  int nf;

  system("mkdir -p tests/logs");
  char filename[BUF_SIZE];
  sprintf(filename, "tests/logs/comparison_test.log");
  srunner_set_log(sr, filename);

  suite_add_tcase(s, tc);

  // Less tests
  tcase_add_test(tc, test_less_zero_vs_zero);
  tcase_add_test(tc, test_less_plus_zero_vs_minus_zero);
  tcase_add_test(tc, test_less_positive_vs_positive);
  tcase_add_test(tc, test_less_negative_vs_negative);

  // Greater tests
  tcase_add_test(tc, test_greater_positive);
  tcase_add_test(tc, test_greater_negative);
  tcase_add_test(tc, test_greater_zero);

  // Less or equal tests
  tcase_add_test(tc, test_less_or_equal_equal);
  tcase_add_test(tc, test_less_or_equal_less);
  tcase_add_test(tc, test_less_or_equal_negative);

  // Greater or equal tests
  tcase_add_test(tc, test_greater_or_equal_equal);
  tcase_add_test(tc, test_greater_or_equal_greater);
  tcase_add_test(tc, test_greater_or_equal_negative);

  // Equal tests
  tcase_add_test(tc, test_equal_positive);
  tcase_add_test(tc, test_equal_negative);
  tcase_add_test(tc, test_equal_zero);
  tcase_add_test(tc, test_equal_not_equal);

  // Not equal tests
  tcase_add_test(tc, test_not_equal_positive);
  tcase_add_test(tc, test_not_equal_different_sign);
  tcase_add_test(tc, test_not_equal_same_value);

  // Complex tests
  tcase_add_test(tc, test_complex_different_scales);
  tcase_add_test(tc, test_complex_large_numbers);

  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  return nf;
}