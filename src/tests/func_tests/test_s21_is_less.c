#include "../s21_decimal_tests.h"

START_TEST(test_zero_vs_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result = s21_is_less(a, b);
  ck_assert_msg(result == COMPARISON_FALSE, "%s\n",
                s21_print_log_binary_op(buf1, a, "<", b, res, result, 1));
}
END_TEST

START_TEST(test_plus_zero_vs_minus_zero) {
  s21_decimal a = {{0, 0, 0, 0}};           // +0
  s21_decimal b = {{0, 0, 0, 0x80000000}};  // -0 (знак в bits[3])
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result1 = s21_is_less(a, b);
  int result2 = s21_is_less(b, a);
  ck_assert_msg(result1 == COMPARISON_FALSE, "%s\n",
                s21_print_log_binary_op(buf1, a, "<", b, res, result1, 1));
  ck_assert_msg(result2 == COMPARISON_FALSE, "%s\n",
                s21_print_log_binary_op(buf1, b, "<", a, res, result2, 1));
}
END_TEST

START_TEST(test_zero_vs_positive) {
  s21_decimal a = {{0, 0, 0, 0}};  // 0
  s21_decimal b = {{5, 0, 0, 0}};  // 5
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result1 = s21_is_less(a, b);
  int result2 = s21_is_less(b, a);
  ck_assert_msg(result1 == COMPARISON_TRUE, "%s\n",
                s21_print_log_binary_op(buf1, a, "<", b, res, result1, 1));
  ck_assert_msg(result2 == COMPARISON_FALSE, "%s\n",
                s21_print_log_binary_op(buf1, b, "<", a, res, result2, 1));
}
END_TEST

START_TEST(test_zero_vs_negative) {
  s21_decimal a = {{0, 0, 0, 0}};           // +0
  s21_decimal b = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result1 = s21_is_less(a, b);
  int result2 = s21_is_less(b, a);
  ck_assert_msg(result1 == COMPARISON_FALSE, "%s\n",
                s21_print_log_binary_op(buf1, a, "<", b, res, result1, 1));
  ck_assert_msg(result2 == COMPARISON_TRUE, "%s\n",
                s21_print_log_binary_op(buf1, b, "<", a, res, result2, 1));
}
END_TEST

START_TEST(test_positive_vs_positive) {
  s21_decimal a = {{3, 0, 0, 0}};
  s21_decimal b = {{7, 0, 0, 0}};
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result1 = s21_is_less(a, b);
  int result2 = s21_is_less(b, a);
  ck_assert_msg(result1 == COMPARISON_TRUE, "%s\n",
                s21_print_log_binary_op(buf1, a, "<", b, res, result1, 1));
  ck_assert_msg(result2 == COMPARISON_FALSE, "%s\n",
                s21_print_log_binary_op(buf1, b, "<", a, res, result2, 1));
}
END_TEST

START_TEST(test_negative_vs_negative) {
  s21_decimal a = {{2, 0, 0, 0x80000000}};  // -2
  s21_decimal b = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result1 = s21_is_less(a, b);
  int result2 = s21_is_less(b, a);
  ck_assert_msg(result1 == COMPARISON_FALSE, "%s\n",
                s21_print_log_binary_op(buf1, a, "<", b, res, result1, 1));
  ck_assert_msg(result2 == COMPARISON_TRUE, "%s\n",
                s21_print_log_binary_op(buf1, b, "<", a, res, result2, 1));
}
END_TEST

START_TEST(test_positive_vs_negative) {
  s21_decimal a = {{10, 0, 0, 0}};          // 10
  s21_decimal b = {{3, 0, 0, 0x80000000}};  // -3
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result1 = s21_is_less(a, b);
  int result2 = s21_is_less(b, a);
  ck_assert_msg(result1 == COMPARISON_FALSE, "%s\n",
                s21_print_log_binary_op(buf1, a, "<", b, res, result1, 1));
  ck_assert_msg(result2 == COMPARISON_TRUE, "%s\n",
                s21_print_log_binary_op(buf1, b, "<", a, res, result2, 1));
}
END_TEST

START_TEST(test_max_positive_vs_one) {
  s21_decimal max = {
      {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};  // максимальное положительное
  s21_decimal one = {{1, 0, 0, 0}};

  int result = s21_is_less(max, one);
  ck_assert_int_eq(result, COMPARISON_FALSE);  // max > 1
}
END_TEST

START_TEST(test_one_vs_max_positive) {
  s21_decimal one = {{1, 0, 0, 0}};
  s21_decimal max = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};

  int result = s21_is_less(one, max);
  ck_assert_int_eq(result, COMPARISON_TRUE);  // 1 < maxsign
}
END_TEST

START_TEST(test_max_negative_vs_minus_one) {
  s21_decimal max_neg = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                          0x80000000}};  // максимальное отрицательное
  s21_decimal minus_one = {{1, 0, 0, 0x80000000}};

  int result = s21_is_less(max_neg, minus_one);
  ck_assert_int_eq(result, COMPARISON_TRUE);  // -max < -1
}
END_TEST

START_TEST(test_minus_one_vs_max_negative) {
  s21_decimal minus_one = {{1, 0, 0, 0x80000000}};
  s21_decimal max_neg = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};

  int result = s21_is_less(minus_one, max_neg);
  ck_assert_int_eq(result, COMPARISON_FALSE);  // -1 > -max
}
END_TEST

START_TEST(test_different_scales_equal_value) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};   // 1.23
  s21_decimal b = {{1230, 0, 0, 0x00030000}};  // 1.230

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_FALSE);  // 1.23 == 1.230
}
END_TEST

START_TEST(test_different_scales_different_value) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};   // 1.23
  s21_decimal b = {{1231, 0, 0, 0x00030000}};  // 1.231

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_TRUE);  // 1.23 < 1.231
}
END_TEST

START_TEST(test_negative_different_scales) {
  s21_decimal a = {{123, 0, 0, 0x80020000}};   // -1.23
  s21_decimal b = {{1230, 0, 0, 0x80030000}};  // -1.230

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_FALSE);  // -1.23 == -1.230
}
END_TEST

START_TEST(test_large_numbers_positive) {
  s21_decimal a = {{0x11111111, 0x22222222, 0x33333333, 0}};
  s21_decimal b = {{0x11111111, 0x22222222, 0x33333334, 0}};

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_TRUE);
}
END_TEST

START_TEST(test_large_numbers_negative) {
  s21_decimal a = {{0x11111111, 0x22222222, 0x33333333, 0x80000000}};
  s21_decimal b = {{0x11111111, 0x22222222, 0x33333334, 0x80000000}};

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_FALSE);  // -a > -b
}
END_TEST

START_TEST(test_same_value_different_sign) {
  s21_decimal positive = {{123, 0, 0, 0}};
  s21_decimal negative = {{123, 0, 0, 0x80000000}};

  int result1 = s21_is_less(positive, negative);
  int result2 = s21_is_less(negative, positive);

  ck_assert_int_eq(result1, COMPARISON_FALSE);  // positive > negative
  ck_assert_int_eq(result2, COMPARISON_TRUE);   // negative < positive
}
END_TEST

START_TEST(test_scale_overflow_prevention) {
  s21_decimal a = {{1000000, 0, 0, 0x00060000}};  // 1.000000
  s21_decimal b = {{1, 0, 0, 0}};                 // 1

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_FALSE);  // 1.000000 == 1
}
END_TEST

START_TEST(test_very_small_positive_numbers) {
  s21_decimal a = {{1, 0, 0, 0x001C0000}};  // 0.0000000000000000000000000001
  s21_decimal b = {{2, 0, 0, 0x001C0000}};  // 0.0000000000000000000000000002

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_TRUE);
}
END_TEST

START_TEST(test_very_small_negative_numbers) {
  s21_decimal a = {{1, 0, 0, 0x801C0000}};  // -0.0000000000000000000000000001
  s21_decimal b = {{2, 0, 0, 0x801C0000}};  // -0.0000000000000000000000000002

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_FALSE);  // -0.000...1 > -0.000...2
}
END_TEST

START_TEST(test_middle_bits_difference) {
  s21_decimal a = {{0, 1, 0, 0}};  // 2^32
  s21_decimal b = {{0, 2, 0, 0}};  // 2^33

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_TRUE);
}
END_TEST

START_TEST(test_high_bits_difference) {
  s21_decimal a = {{0, 0, 1, 0}};  // 2^64
  s21_decimal b = {{0, 0, 2, 0}};  // 2^65

  int result = s21_is_less(a, b);
  ck_assert_int_eq(result, COMPARISON_TRUE);
}
END_TEST

int test_s21_is_less(void) {
  Suite* s1 = suite_create("test_s21_is_less");
  TCase* tc1_0 = tcase_create("core");
  SRunner* sr = srunner_create(s1);
  int nf;

  system("mkdir -p tests/logs");
  char full_filename[BUF_SIZE];
  sprintf(full_filename, "tests/logs/%s.log", __FILE_NAME__);
  srunner_set_log(sr, full_filename);

  suite_add_tcase(s1, tc1_0);

  tcase_add_test(tc1_0, test_zero_vs_zero);
  tcase_add_test(tc1_0, test_plus_zero_vs_minus_zero);
  tcase_add_test(tc1_0, test_zero_vs_positive);
  tcase_add_test(tc1_0, test_zero_vs_negative);
  tcase_add_test(tc1_0, test_positive_vs_positive);
  tcase_add_test(tc1_0, test_negative_vs_negative);
  tcase_add_test(tc1_0, test_positive_vs_negative);

  tcase_add_test(tc1_0, test_max_positive_vs_one);
  tcase_add_test(tc1_0, test_one_vs_max_positive);
  tcase_add_test(tc1_0, test_max_negative_vs_minus_one);
  tcase_add_test(tc1_0, test_minus_one_vs_max_negative);
  tcase_add_test(tc1_0, test_different_scales_equal_value);
  tcase_add_test(tc1_0, test_different_scales_different_value);
  tcase_add_test(tc1_0, test_negative_different_scales);
  tcase_add_test(tc1_0, test_large_numbers_positive);
  tcase_add_test(tc1_0, test_large_numbers_negative);
  tcase_add_test(tc1_0, test_same_value_different_sign);
  tcase_add_test(tc1_0, test_scale_overflow_prevention);
  tcase_add_test(tc1_0, test_very_small_positive_numbers);
  tcase_add_test(tc1_0, test_very_small_negative_numbers);
  tcase_add_test(tc1_0, test_middle_bits_difference);
  tcase_add_test(tc1_0, test_high_bits_difference);

  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  return nf;
}