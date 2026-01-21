#include <check.h>

#include "../s21_decimal_tests.h"

START_TEST(remove_trailing_zeros) {
  srand(time(NULL) + _i);
  int pow_ten = rand() % 17;
  int low_bits = rand();
  s21_decimal a = s21_decimal_from_ints(low_bits, 0, 0, 0);
  s21_decimal dec_tens = s21_decimal_get_ten_power(pow_ten);
  s21_decimal ten_a = s21_decimal_binary_mul(a, dec_tens).decimals[0];
  int sign = rand() % 2;
  s21_set_sign(&ten_a, sign);
  s21_set_sign(&a, sign);
  s21_set_exp(&ten_a, pow_ten);
  s21_decimal res = s21_remove_trailing_zero(ten_a);
  int result = s21_validate_status(OK, ten_a, dec_tens, res, &a);
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};
  ck_assert_msg(
      result, "%s========%s",
      s21_print_log_binary_op(buf1, a, "*", dec_tens, ten_a, pow_ten, 1),
      s21_print_log_unary_op(buf2, ten_a, "rtz", res, result, 1));
}
END_TEST

START_TEST(decimal_mul_zero) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_0();
  s21_decimal res;
  int status = s21_mul(a, b, &res);
  s21_decimal expected = s21_decimal_get_0();
  int result = s21_validate_status(status, a, b, res, &expected);
  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "*", b, res, status, 1));
}
END_TEST

START_TEST(decimal_mul_one) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_decimal_get_1();
  s21_decimal res;
  int status = s21_mul(a, b, &res);
  int result = s21_validate_status(status, a, b, res, &a);
  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "*", b, res, status, 1));
}
END_TEST

START_TEST(decimal_a_mul_b) {
  srand(time(NULL) + _i);

  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();

  a.bits[2] = rand() % 2 ? 0 : a.bits[2];
  b.bits[2] = rand() % 2 ? 0 : b.bits[2];

  s21_decimal res1, res2;

  int status1 = s21_mul(a, b, &res1);
  int status2 = s21_mul(b, a, &res2);

  int result = s21_is_equal(res1, res2);

  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};

  ck_assert_msg(result, "%s========%s",
                s21_print_log_binary_op(buf1, a, "*", b, res1, status1, 1),
                s21_print_log_binary_op(buf2, b, "*", a, res2, status2, 1));
}
END_TEST

START_TEST(decimal_mul_div) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();
  a.bits[2] = b.bits[2] = 0;
  b.bits[1] = 0;

  s21_set_exp(&a, s21_get_exp(a) % 14);
  s21_set_exp(&b, s21_get_exp(b) % 14);
  a = s21_remove_trailing_zero(a);
  b = s21_remove_trailing_zero(b);

  s21_decimal res1;
  s21_decimal res2;

  int status1 = s21_mul(a, b, &res1);
  int status2 = s21_div(res1, b, &res2);

  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};

  int result = s21_validate_status(status2, res1, b, res2, &a);
  ck_assert_msg(result, "%s========%s\n",
                s21_print_log_binary_op(buf1, a, "*", b, res1, status1, 1),
                s21_print_log_binary_op(buf2, res1, "/", b, res2, status2, 1));
}
END_TEST

START_TEST(mul_both_zero) {
  s21_decimal a = s21_decimal_get_0();
  s21_decimal b = s21_decimal_get_0();
  s21_decimal res;

  int status = s21_mul(a, b, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(s21_is_equal(res, s21_decimal_get_0()), 1);
}
END_TEST

START_TEST(div_by_zero) {
  s21_decimal a = s21_decimal_get_1();
  s21_decimal b = s21_decimal_get_0();
  s21_decimal res;

  int status = s21_div(a, b, &res);

  ck_assert_int_eq(status, DIV_BY_ZERO);
}
END_TEST

START_TEST(div_zero_quotient) {
  s21_decimal a = s21_decimal_from_parts(0, 0, 1, 0, 0);  // 1
  s21_decimal b = s21_decimal_from_parts(0, 0, 2, 0, 0);  // 2
  s21_decimal res;

  int status = s21_div(a, b, &res);

  ck_assert_int_eq(status, OK);
}
END_TEST

START_TEST(div_too_small) {
  s21_decimal a =
      s21_decimal_from_parts(1, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
  s21_decimal b = s21_decimal_from_parts(0, 28, 1, 0, 0);

  s21_decimal res;

  int status = s21_div(a, b, &res);

  ck_assert_int_eq(status, TOO_SMALL);
}
END_TEST

START_TEST(div_too_big) {
  s21_decimal a = s21_decimal_from_parts(0, 28, 1, 0, 0);
  s21_decimal b = s21_decimal_from_parts(0, 0, 1, 0, 0);
  s21_decimal res;

  int status = s21_div(a, b, &res);

  ck_assert_int_eq(status, TOO_BIG);
}
END_TEST

START_TEST(div_overflow_positive) {
  s21_decimal a =
      s21_decimal_from_parts(0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
  s21_decimal b = s21_decimal_from_parts(0, 1, 5, 0, 0);
  s21_decimal res;

  int status = s21_div(a, b, &res);
  ck_assert_int_eq(status, TOO_BIG);
}
END_TEST

START_TEST(div_overflow_negative) {
  s21_decimal a =
      s21_decimal_from_parts(1, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
  s21_decimal b = s21_decimal_from_parts(0, 1, 5, 0, 0);
  s21_decimal res;

  int status = s21_div(a, b, &res);
  ck_assert_int_eq(status, TOO_SMALL);
}
END_TEST

START_TEST(div_exp_overflow_positive) {
  s21_decimal a = s21_decimal_from_parts(0, DECIMAL_MAX_EXP + 1, 1, 0, 0);
  s21_decimal b = s21_decimal_from_parts(0, 0, 1, 0, 0);
  s21_decimal res;

  int status = s21_div(a, b, &res);
  ck_assert_int_eq(status, TOO_BIG);
}
END_TEST

START_TEST(div_exp_overflow_negative) {
  s21_decimal a = s21_decimal_from_parts(1, DECIMAL_MAX_EXP + 1, 1, 0, 0);
  s21_decimal b = s21_decimal_from_parts(0, 0, 1, 0, 0);
  s21_decimal res;

  int status = s21_div(a, b, &res);
  ck_assert_int_eq(status, TOO_SMALL);
}
END_TEST

START_TEST(overflow_exp_less_than_max) {
  s21_decimal a = {0};
  s21_decimal b = {0};
  s21_decimal* res = {0};

  int status = s21_mul(a, b, res);
  ck_assert_int_eq(status, OK);
}
END_TEST

START_TEST(div_rem_loop) {
  s21_decimal a = s21_decimal_from_parts(0, 0, 123, 0, 0);  // 123
  s21_decimal b = s21_decimal_from_parts(0, 0, 10, 0, 0);   // 10
  s21_decimal res;

  int status = s21_div(a, b, &res);
  ck_assert_int_eq(status, OK);
}
END_TEST

START_TEST(decimal_a_add_b) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();

  a.bits[2] = rand() % 2 ? 0 : a.bits[2];
  b.bits[2] = rand() % 2 ? 0 : b.bits[2];

  s21_decimal res1, res2;
  int status1 = s21_add(a, b, &res1);
  int status2 = s21_add(b, a, &res2);
  int result = s21_validate_status(status1, a, b, res1, NULL) &&
               s21_validate_status(status2, b, a, res2, NULL);
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s========%s",
                s21_print_log_binary_op(buf1, a, "+", b, res1, status1, 1),
                s21_print_log_binary_op(buf2, b, "+", a, res2, status2, 1));
}
END_TEST

START_TEST(decimal_add_zero) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal zero = s21_decimal_get_0();
  s21_decimal res;
  int status = s21_add(a, zero, &res);
  int result = s21_validate_status(status, a, zero, res, &a);
  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "+", zero, res, status, 1));
}
END_TEST

START_TEST(decimal_add_self) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal res = {0};
  s21_decimal two = s21_decimal_get_2();
  s21_decimal doubled = {0};
  int mul_status = s21_mul(a, two, &doubled);
  int add_status = s21_add(a, a, &res);
  int result = s21_validate_status(add_status, a, a, res, &doubled);
  char buf1[BUF_SIZE] = {0};
  char buf2[BUF_SIZE] = {0};
  ck_assert_msg(
      result, "%s========%s",
      s21_print_log_binary_op(buf1, a, "+", a, res, add_status, 1),
      s21_print_log_binary_op(buf2, a, "*", two, doubled, mul_status, 1));
}
END_TEST

START_TEST(decimal_add_diff_sign) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_decimal_from_ints(10, 0, 0, 0);
  s21_decimal b = s21_decimal_from_ints(5, 0, 0, 0);
  s21_set_sign(&b, 1);
  s21_decimal res, expected = s21_decimal_from_ints(5, 0, 0, 0);
  int status = s21_add(a, b, &res);
  int result = s21_validate_status(status, a, b, res, &expected);
  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "+", b, res, status, 1));
}
END_TEST

START_TEST(decimal_add_overflow) {
  srand(time(NULL) + _i);
  s21_decimal max =
      s21_decimal_from_ints(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0);
  s21_decimal one = s21_decimal_get_1();
  s21_decimal res;
  int status = s21_add(max, one, &res);
  int result = s21_validate_status(status, max, one, res, NULL);
  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, max, "+", one, res, status, 1));
}
END_TEST

START_TEST(add_overflow_upper_bits) {
  s21_decimal a =
      s21_decimal_from_parts(0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
  s21_decimal b =
      s21_decimal_from_parts(0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
  s21_decimal res;

  int status = s21_add(a, b, &res);
  ck_assert_int_eq(status, TOO_BIG);
}
END_TEST

START_TEST(add_overflow_upper_bits_negative) {
  s21_decimal a =
      s21_decimal_from_parts(1, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
  s21_decimal b =
      s21_decimal_from_parts(1, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
  s21_decimal res;

  int status = s21_add(a, b, &res);
  ck_assert_int_eq(status, TOO_SMALL);
}
END_TEST

START_TEST(decimal_sub_zero) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal zero = s21_decimal_get_0();
  s21_decimal res;
  int status = s21_sub(a, zero, &res);
  int result = s21_validate_status(status, a, zero, res, &a);
  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", zero, res, status, 1));
}
END_TEST

START_TEST(decimal_sub_self) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_decimal res;

  s21_decimal expected = s21_decimal_get_0();

  int status = s21_sub(a, a, &res);

  if (s21_is_decimal_equal_zero(res)) {
    s21_set_exp(&expected, s21_get_exp(res));
    s21_set_sign(&expected, s21_get_sign(res));
  }
  int result = s21_validate_status(status, a, a, res, &expected);

  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", a, res, status, 1));
}
END_TEST

START_TEST(decimal_sub_underflow) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_decimal_get_0();
  s21_decimal b = s21_decimal_from_ints(1, 0, 0, 0);
  s21_decimal res;
  s21_decimal expected = s21_decimal_from_parts(1, 0, 1, 0, 0);
  int status = s21_sub(a, b, &res);
  int result = s21_validate_status(status, a, b, res, &expected);
  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", b, res, status, 1));
}
END_TEST

START_TEST(decimal_sub_signs) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_decimal_from_ints(5, 0, 0, 0);
  s21_decimal b = s21_decimal_from_ints(5, 0, 0, 0);
  s21_set_sign(&b, 1);
  s21_decimal res, expected = s21_decimal_from_ints(10, 0, 0, 0);
  int status = s21_sub(a, b, &res);
  int result = s21_validate_status(status, a, b, res, &expected);
  char buf[BUF_SIZE] = {0};
  ck_assert_msg(result, "%s",
                s21_print_log_binary_op(buf, a, "-", b, res, status, 1));
}
END_TEST

START_TEST(decimal_mul_null) {
  s21_decimal a = s21_rand_dec();
  s21_decimal b = s21_rand_dec();
  int status = s21_mul(a, b, NULL);
  ck_assert_int_eq(status, ERROR);
}
END_TEST

START_TEST(decimal_mul_scale_too_big) {
  s21_decimal a = s21_decimal_from_parts(0, 20, 0xFFFFFFFF, 0, 0);
  s21_decimal b = s21_decimal_from_parts(0, 10, 0xFFFFFFFF, 0, 0);
  s21_decimal res;
  int status = s21_mul(a, b, &res);
  ck_assert_int_eq(status, TOO_BIG);
}
END_TEST

START_TEST(decimal_mul_scale_too_small) {
  s21_decimal a = s21_decimal_from_parts(0, 20, 0xFFFFFFFF, 0, 0);
  s21_decimal b = s21_decimal_from_parts(1, 10, 0xFFFFFFFF, 0, 0);
  s21_decimal res;
  int status = s21_mul(a, b, &res);
  ck_assert_int_eq(status, TOO_SMALL);
}
END_TEST

int test_s21_arithmetics(void) {
  Suite* s1 = suite_create("test_s21_arithmetics");
  SRunner* sr = srunner_create(s1);
  int nf;

  /* User-specified pre-run code */

  system("mkdir -p tests/logs");
  char full_filename[BUF_SIZE];
  sprintf(full_filename, "tests/logs/%s.log", __FILE_NAME__);
  srunner_set_log(sr, full_filename);

  TCase* tc_remove = tcase_create("remove_trailing_zeros");
  suite_add_tcase(s1, tc_remove);
  tcase_add_loop_test(tc_remove, remove_trailing_zeros, 0, N_TESTS);

  TCase* tc_mul = tcase_create("mul");
  suite_add_tcase(s1, tc_mul);
  tcase_add_loop_test(tc_mul, decimal_mul_zero, 0, N_TESTS);
  tcase_add_loop_test(tc_mul, decimal_mul_one, 0, N_TESTS);
  tcase_add_loop_test(tc_mul, decimal_a_mul_b, 0, N_TESTS);
  tcase_add_test(tc_mul, mul_both_zero);
  tcase_add_test(tc_mul, decimal_mul_null);
  tcase_add_test(tc_mul, decimal_mul_scale_too_big);
  tcase_add_test(tc_mul, decimal_mul_scale_too_small);

  TCase* tc_add = tcase_create("add");
  suite_add_tcase(s1, tc_add);
  tcase_add_loop_test(tc_add, decimal_add_zero, 0, N_TESTS);
  tcase_add_loop_test(tc_add, decimal_add_self, 0, N_TESTS);
  tcase_add_loop_test(tc_add, decimal_add_diff_sign, 0, N_TESTS);
  tcase_add_test(tc_add, decimal_add_overflow);
  tcase_add_test(tc_add, add_overflow_upper_bits);
  tcase_add_test(tc_add, add_overflow_upper_bits_negative);

  TCase* tc_sub = tcase_create("sub");
  suite_add_tcase(s1, tc_sub);
  tcase_add_loop_test(tc_sub, decimal_sub_zero, 0, N_TESTS);
  tcase_add_loop_test(tc_sub, decimal_sub_self, 0, N_TESTS);
  tcase_add_test(tc_sub, decimal_sub_underflow);
  tcase_add_test(tc_sub, decimal_sub_signs);

  TCase* tc_div = tcase_create("div");
  suite_add_tcase(s1, tc_div);
  // tcase_add_loop_test(tc_div, decimal_mul_div, 0, N_TESTS);
  tcase_add_test(tc_div, div_by_zero);
  tcase_add_test(tc_div, div_zero_quotient);
  tcase_add_test(tc_div, div_too_small);
  tcase_add_test(tc_div, div_too_big);
  tcase_add_test(tc_div, div_overflow_positive);
  tcase_add_test(tc_div, div_overflow_negative);
  tcase_add_test(tc_div, div_exp_overflow_positive);
  tcase_add_test(tc_div, div_exp_overflow_negative);
  tcase_add_test(tc_div, div_rem_loop);

  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  /* User-specified post-run code */
  return nf;
}
