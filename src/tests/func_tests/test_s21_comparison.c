#include "../s21_decimal_tests.h"

START_TEST(not_eq) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result = s21_is_equal(a, b) == 0;
  ck_assert_msg(result, "%s\n",
                s21_print_log_binary_op(buf1, a, "!=", b, res, result, 1));
}
END_TEST

START_TEST(eq) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result = s21_is_equal(a, a) == 1;
  ck_assert_msg(result, "%s\n",
                s21_print_log_binary_op(buf1, a, "==", a, res, result, 1));
}
END_TEST

START_TEST(eq_with_zero) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_decimal_from_ints(rand(), 0, 0, 0);
  int power = (rand() % DECIMAL_MAX_EXP / 2);
  s21_decimal b =
      s21_decimal_binary_mul(a, s21_decimal_get_ten_power(power)).decimals[0];
  s21_set_exp(&b, power);

  s21_decimal res = {0};
  char buf1[BUF_SIZE] = {0};

  int result = s21_is_equal(a, b) == 1;
  ck_assert_msg(result, "%s\n",
                s21_print_log_binary_op(buf1, a, "==", b, res, result, 1));
}
END_TEST

START_TEST(is_equal_zero_signs) {
  s21_decimal pos_zero = s21_decimal_from_parts(0, 0, 0, 0, 0);  // +0
  s21_decimal neg_zero = s21_decimal_from_parts(1, 0, 0, 0, 0);  // -0

  ck_assert_int_eq(s21_is_equal(pos_zero, neg_zero), 1);
  ck_assert_int_eq(s21_is_equal(neg_zero, pos_zero), 1);
}
END_TEST

int test_s21_comparison(void) {
  Suite* s1 = suite_create("test_s21_comparison");
  TCase* tc1_0 = tcase_create("eq");
  SRunner* sr = srunner_create(s1);
  int nf;

  /* User-specified pre-run code */

  system("mkdir -p tests/logs");
  char full_filename[BUF_SIZE];
  sprintf(full_filename, "tests/logs/%s.log", __FILE_NAME__);
  srunner_set_log(sr, full_filename);

  suite_add_tcase(s1, tc1_0);
  tcase_add_loop_test(tc1_0, not_eq, 0, N_TESTS);
  tcase_add_loop_test(tc1_0, eq, 0, N_TESTS);
  tcase_add_loop_test(tc1_0, eq_with_zero, 0, N_TESTS);
  tcase_add_test(tc1_0, is_equal_zero_signs);

  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  /* User-specified post-run code */
  return nf;
}
