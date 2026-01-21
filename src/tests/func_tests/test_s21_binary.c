#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_decimal_tests.h"

START_TEST(decimal_shift) {
  srand(time(NULL) + _i);
  int shift = rand() % 128;

  s21_int256 a = s21_128_to_256(s21_rand_dec());
  s21_int256 res1 = s21_int256_shift(a, -shift);
  s21_int256 res2 = s21_int256_shift(res1, shift);
  int result = s21_decimal_binary_compare(a.decimals[0], res2.decimals[0]) == 0;
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};

  ck_assert_msg(
      result, "%s%s%d\n", s21_print_log_unary_op(buf1, a, "<<", res1, shift, 0),
      s21_print_log_unary_op(buf2, res1, ">>", res2, shift, 0), result);
}

START_TEST(decimal_clz) {
  s21_decimal a = s21_decimal_get_1();
  int res = s21_decimal_binary_clz(a) == 127;
  ck_assert_msg(res, "\n%d\n", res);

  a = s21_decimal_get_0();
  res = s21_decimal_binary_clz(a) == 128;
  ck_assert_msg(res, "\n%d\n", res);

  a = s21_decimal_from_ints(0, 0, 0, 1 << 31);
  res = s21_decimal_binary_clz(a) == 0;
  ck_assert_msg(res, "\n%d\n", res);
}
END_TEST

/*         Compare        */

START_TEST(is_eq_zero) {
  s21_decimal a = s21_decimal_get_0();
  int res = s21_is_decimal_binary_equal_zero(a);

  char buf[BUF_SIZE] = {0};

  ck_assert_msg(res, "%s", s21_print_log_unary_op(buf, a, "=", a, res, 0));
}
END_TEST

START_TEST(not_eq_zero) {
  s21_decimal a = s21_decimal_from_ints(0, 21435345, 0, 0);
  int res = s21_is_decimal_binary_equal_zero(a);

  char buf[BUF_SIZE] = {0};

  ck_assert_msg(!res, "%s", s21_print_log_unary_op(buf, a, "=", a, res, 0));
}
END_TEST

START_TEST(a_gt_b) {
  s21_decimal a = s21_decimal_from_ints(1, 0, 0, 0);
  s21_decimal b = s21_decimal_from_ints(0, 2, 1, 0);
  int res = s21_decimal_binary_compare(a, b);

  char buf[BUF_SIZE] = {0};

  ck_assert_msg(res == -1, "%s",
                s21_print_log_unary_op(buf, a, ">", b, res, 0));
}
END_TEST

START_TEST(a_lt_b) {
  s21_decimal a = s21_decimal_from_ints(0, 0, 1, 0);
  s21_decimal b = s21_decimal_from_ints(0, 2, 1, 0);
  int res = s21_decimal_binary_compare(a, b);

  char buf[BUF_SIZE] = {0};

  ck_assert_msg(res == -1, "%s",
                s21_print_log_unary_op(buf, a, ">", b, res, 0));
}
END_TEST

START_TEST(a_eq_b) {
  s21_decimal a = s21_decimal_from_ints(0, 2, 1, 0);
  s21_decimal b = s21_decimal_from_ints(0, 2, 1, 0);
  int res = s21_decimal_binary_compare(a, b);

  char buf[BUF_SIZE] = {0};

  ck_assert_msg(res == 0, "%s", s21_print_log_unary_op(buf, a, ">", b, res, 0));
}
END_TEST

START_TEST(int256_compare_high_greater) {
  s21_int256 a = {0};
  s21_int256 b = {0};

  a.decimals[1].bits[3] = 5;
  b.decimals[1].bits[3] = 3;

  ck_assert_int_eq(s21_int256_binary_compare(a, b), 1);
}
END_TEST

START_TEST(int256_compare_high_less) {
  s21_int256 a = {0};
  s21_int256 b = {0};

  a.decimals[1].bits[2] = 10;
  b.decimals[1].bits[2] = 20;

  ck_assert_int_eq(s21_int256_binary_compare(a, b), -1);
}
END_TEST

/*        Add / Sub       */

/**
 * @brief (a + b) = (b + a)
 */
START_TEST(a_plus_b_b_plus_a) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();
  s21_decimal res1 = s21_decimal_binary_add(a, b);
  s21_decimal res2 = s21_decimal_binary_add(b, a);

  int result = memcmp(&res1, &res2, sizeof(s21_decimal)) == 0;
  char buf[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", b, res1, result, 0));
}
END_TEST

/**
 * @brief (a - b) + b = a
 */
START_TEST(reverse_sub) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();
  s21_decimal c = s21_decimal_binary_sub(a, b);
  s21_decimal res = s21_decimal_binary_add(c, b);

  int result = memcmp(&res, &a, sizeof(s21_decimal)) == 0;
  char buf[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", b, res, result, 0));
}
END_TEST

/**
 * @brief (a - 0) = a
 */
START_TEST(zero_sub) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_0();
  s21_decimal res = s21_decimal_binary_sub(a, b);

  int result = !memcmp(&a, &res, sizeof(s21_decimal));
  char buf[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", b, res, result, 0));
}
END_TEST

/**
 * @brief (a + 0) = a
 */
START_TEST(zero_add) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_0();
  s21_decimal res = s21_decimal_binary_add(a, b);

  int result = !memcmp(&a, &res, sizeof(s21_decimal));
  char buf[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", b, res, result, 0));
}
END_TEST

/**
 * @brief (a - a) = 0
 */
START_TEST(eq_sub) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal res = s21_decimal_binary_sub(a, a);

  int result = s21_is_decimal_binary_equal_zero(res);
  char buf[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", a, res, result, 0));
}
END_TEST

/*        Mul / Div       */

/**
 * @brief (a * 0) = 0
 */
START_TEST(zero_mul) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_0();
  s21_int256 res = s21_decimal_binary_mul(a, b);

  int result = s21_is_decimal_binary_equal_zero(res.decimals[0]) &&
               s21_is_decimal_binary_equal_zero(res.decimals[1]);
  char buf[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "*", b, res, result, 0));
}
END_TEST

/**
 * @brief (a * 1) = a
 */
START_TEST(one_mul) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_1();
  s21_int256 res = s21_decimal_binary_mul(a, b);

  int result = !memcmp(&a, &res.decimals[0], sizeof(s21_decimal));
  char buf[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "*", b, res, result, 0));
}
END_TEST

/**
 * @brief (a * 2) = a + a
 */
START_TEST(two_mul) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_2();
  s21_int256 res1 = s21_decimal_binary_mul(a, b);
  s21_decimal res2 = s21_decimal_binary_add(a, a);

  int result = !memcmp(&res1.decimals[0], &res2, sizeof(s21_decimal));
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s%s",
                s21_print_log_binary_op(buf1, a, "*", b, res1, result, 0),
                s21_print_log_binary_op(buf2, a, "+", a, res2, result, 0));
}
END_TEST

/**
 * @brief a * b = b * a
 */
START_TEST(a_mul_b) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();

  s21_int256 res1 = s21_decimal_binary_mul(a, b);
  s21_int256 res2 = s21_decimal_binary_mul(b, a);

  int result = !memcmp(&res1, &res2, sizeof(s21_int256));
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s\n================\n%s",
                s21_print_log_binary_op(buf1, a, "*", b, res1, result, 0),
                s21_print_log_binary_op(buf2, b, "*", a, res2, result, 0));
}
END_TEST

/**
 * @brief (0 / a) = 0 + 0
 */
START_TEST(zero_div) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_decimal_get_0();
  s21_decimal b = s21_rand_dec();
  s21_decimal rem;
  s21_decimal res = s21_decimal_binary_div(a, b, &rem);

  int result = s21_is_decimal_binary_equal_zero(res) &&
               s21_is_decimal_binary_equal_zero(rem);
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s========%s",
                s21_print_log_binary_op(buf1, a, "/", b, res, result, 0),
                s21_print_log_binary_op(buf2, a, "%", b, rem, result, 0));
}
END_TEST

/**
 * @brief (a / 1) = a * 1 + rem
 */
START_TEST(div_one) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_1();
  s21_decimal rem;
  s21_decimal res = s21_decimal_binary_div(a, b, &rem);

  int result = !memcmp(&a, &res, sizeof(s21_decimal)) &&
               s21_is_decimal_binary_equal_zero(rem);
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s========%s",
                s21_print_log_binary_op(buf1, a, "/", b, res, result, 0),
                s21_print_log_binary_op(buf2, a, "%", b, rem, result, 0));
}
END_TEST

/**
 * @brief (1 / a) = 0 * a + rem
 */
START_TEST(one_div) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_decimal_get_1();
  s21_decimal b = s21_rand_dec();
  s21_decimal rem;
  s21_decimal res = s21_decimal_binary_div(a, b, &rem);

  int result = !memcmp(&a, &rem, sizeof(s21_decimal)) &&
               s21_is_decimal_binary_equal_zero(res);
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s========%s",
                s21_print_log_binary_op(buf1, a, "/", b, res, result, 0),
                s21_print_log_binary_op(buf2, a, "%", b, rem, result, 0));
}
END_TEST

/**
 * @brief (a / 2) = b + b + rem
 */
START_TEST(div_two) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_2();
  s21_decimal rem;
  s21_decimal res1 = s21_decimal_binary_div(a, b, &rem);
  s21_decimal res2 =
      s21_decimal_binary_add(s21_decimal_binary_add(res1, res1), rem);

  int result = !memcmp(&res2, &a, sizeof(s21_decimal));
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};
  char buf3[BUF_SIZE] = {0};

  ck_assert_msg(
      result, "%s========%s========%s",
      s21_print_log_binary_op(buf1, a, "/", b, res1, result, 0),
      s21_print_log_binary_op(buf2, a, "%", b, rem, result, 0),
      s21_print_log_binary_op(buf3, res1, "+", res1, res2, result, 0));
}
END_TEST

/**
 * @brief (a / b) = b * (a / b) + rem
 */
START_TEST(reverse_div_mul) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();

  s21_decimal rem;
  s21_decimal res = s21_decimal_binary_div(a, b, &rem);

  s21_int256 c = s21_decimal_binary_mul(b, res);
  s21_int256 res_a = s21_int256_binary_add(c, s21_128_to_256(rem));

  int result = !memcmp(&res_a, &a, sizeof(s21_decimal));
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};
  char buf3[BUF_SIZE] = {0};
  char buf4[BUF_SIZE] = {0};
  char buf5[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s========%s========%s========%s",
                s21_print_log_binary_op(buf1, a, "/", b, res, result, 0),
                s21_print_log_binary_op(buf2, a, "%", b, rem, result, 0),
                s21_print_log_binary_op(buf3, b, "*", res, c, result, 0),
                s21_print_log_binary_op(buf4, c, "+", rem, res_a, result, 0));
}
END_TEST

int test_decimal_binary(void) {
  Suite* s1 = suite_create("test_s21_binary");
  TCase* tc1_0 = tcase_create("compare");
  TCase* tc1_1 = tcase_create("add_sub");
  TCase* tc1_2 = tcase_create("mul_div");
  SRunner* sr = srunner_create(s1);
  int nf;

  /* User-specified pre-run code */

  system("mkdir -p tests/logs");
  char full_filename[BUF_SIZE];
  sprintf(full_filename, "tests/logs/%s.log", __FILE_NAME__);
  srunner_set_log(sr, full_filename);

  suite_add_tcase(s1, tc1_0);
  tcase_add_test(tc1_0, decimal_clz);
  tcase_add_loop_test(tc1_0, decimal_shift, 0, N_TESTS);
  tcase_add_test(tc1_0, is_eq_zero);
  tcase_add_test(tc1_0, not_eq_zero);
  tcase_add_test(tc1_0, a_eq_b);
  tcase_add_test(tc1_0, a_gt_b);
  tcase_add_test(tc1_0, a_lt_b);
  tcase_add_test(tc1_0, int256_compare_high_greater);
  tcase_add_test(tc1_0, int256_compare_high_less);

  suite_add_tcase(s1, tc1_1);
  tcase_add_loop_test(tc1_1, reverse_sub, 0, N_TESTS);
  tcase_add_loop_test(tc1_1, eq_sub, 0, N_TESTS);
  tcase_add_loop_test(tc1_1, zero_sub, 0, N_TESTS);
  tcase_add_loop_test(tc1_1, zero_add, 0, N_TESTS);

  suite_add_tcase(s1, tc1_2);
  tcase_add_loop_test(tc1_2, zero_mul, 0, N_TESTS);
  tcase_add_loop_test(tc1_2, one_mul, 0, N_TESTS);
  tcase_add_loop_test(tc1_2, two_mul, 0, N_TESTS);

  tcase_add_loop_test(tc1_2, zero_div, 0, N_TESTS);
  tcase_add_loop_test(tc1_2, div_one, 0, N_TESTS);
  tcase_add_loop_test(tc1_2, one_div, 0, N_TESTS);
  tcase_add_loop_test(tc1_2, div_two, 0, N_TESTS);

  tcase_add_loop_test(tc1_2, a_mul_b, 0, N_TESTS);
  tcase_add_loop_test(tc1_2, reverse_div_mul, 0, N_TESTS);

  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  /* User-specified post-run code */
  return nf;
}
