#include <check.h>
#include <string.h>

#include "../s21_decimal_tests.h"

/* ----------------- NEGATE TESTS ----------------- */

void check_negate(s21_decimal input) {
  s21_decimal res;
  int status = s21_negate(input, &res);
  ck_assert_int_eq(status, 0);
  int input_sign = (input.bits[3] >> 31) & 1;
  int res_sign = (res.bits[3] >> 31) & 1;
  ck_assert_int_eq(res_sign, !input_sign);
}

START_TEST(negate_zero_positive) {
  s21_decimal a = {{0, 0, 0, 0}};
  check_negate(a);
}
END_TEST

START_TEST(negate_zero_negative) {
  s21_decimal a = {{0, 0, 0, 1u << 31}};
  check_negate(a);
}
END_TEST

START_TEST(negate_bigboy) {
  s21_decimal a = s21_decimal_get_max();
  check_negate(a);
}
END_TEST

START_TEST(negate_big_scale_max) {
  s21_decimal a = s21_decimal_get_max();
  a.bits[3] |= (28 << 16);
  check_negate(a);
}
END_TEST

START_TEST(negate_random) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  check_negate(a);
}
END_TEST

START_TEST(negate_random_with_scale) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  a.bits[3] |= ((rand() % 29) << 16);
  check_negate(a);
}
END_TEST

START_TEST(negate_big_scale_random) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  a.bits[3] |= (28 << 16);
  check_negate(a);
}
END_TEST

START_TEST(negate_uninitialized_value) {
  s21_decimal a;
  s21_decimal* res = {0};
  int status = s21_negate(a, res);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(negate_null_result) {
  s21_decimal a = s21_rand_dec();
  int status = s21_negate(a, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

/* ----------------- TRUNCATE TESTS ----------------- */

START_TEST(truncate_zero_positive) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal expected = a;
  s21_set_exp(&expected, 0);

  s21_decimal res;
  int status = s21_truncate(a, &res);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_zero_negative) {
  s21_decimal a = {{0, 0, 0, 1u << 31}};
  s21_decimal expected = a;
  s21_set_exp(&expected, 0);

  s21_decimal res;
  int status = s21_truncate(a, &res);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_no_scale) {
  s21_decimal a = s21_rand_dec();
  s21_set_exp(&a, 0);

  s21_decimal expected = a;  // scale = 0 → результат = само число
  s21_decimal res;
  int status = s21_truncate(a, &res);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_remove_fraction) {
  s21_decimal a = s21_decimal_from_parts(0, 3, 123456, 0, 0);  // 123.456
  s21_decimal expected =
      s21_decimal_from_parts(0, 0, 123, 0, 0);  // truncate → 123

  s21_decimal res;
  int status = s21_truncate(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_negative_values) {
  s21_decimal a = s21_decimal_from_parts(1, 2, 789012, 0, 0);  // -7890.12
  s21_decimal expected =
      s21_decimal_from_parts(1, 0, 7890, 0, 0);  // truncate → -7890

  s21_decimal res;
  int status = s21_truncate(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_big_scale) {
  s21_decimal a = s21_decimal_get_max();
  s21_set_exp(&a, 28);

  s21_decimal expected = s21_decimal_from_parts(0, 0, 7, 0, 0);
  s21_decimal res;
  int status = s21_truncate(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_full_decimal) {
  s21_decimal a =
      s21_decimal_from_parts(0, 3, 0x000F1206, 0x075BCD15, 0x13B13B15);

  s21_decimal expected =
      s21_decimal_from_parts(0, 0, 0xAF5C2CD1, 0x19DD0511, 0x50A8E);

  s21_decimal res;
  int status = s21_truncate(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_full_decimal_large_scale) {
  s21_decimal a =
      s21_decimal_from_parts(0, 27, 0x55555555, 0x98765432, 0x12345678);

  s21_decimal expected = s21_decimal_from_parts(0, 0, 0x00000005, 0, 0);

  s21_decimal res;
  int status = s21_truncate(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_only_fraction) {
  s21_decimal a = {{123, 0, 0, 6 << 16}};  // 0.000123
  s21_decimal expected = {{0, 0, 0, 0}};   // truncate = 0

  s21_decimal res;
  int status = s21_truncate(a, &res);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(truncate_not_valid_decimal) {
  s21_decimal a = s21_decimal_from_ints(1, 2, 3, 435145243);
  s21_decimal res;
  int status = s21_truncate(a, &res);
  ck_assert_int_eq(status, 1);
}

START_TEST(truncate_uninitialized) {
  s21_decimal a;
  s21_decimal* res = {0};
  int status = s21_truncate(a, res);
  ck_assert_int_eq(status, 1);
}

START_TEST(truncate_null) {
  s21_decimal a = s21_decimal_from_parts(0, 4, 1234, 4312, 1235);
  s21_decimal* res = NULL;
  int status = s21_truncate(a, res);
  ck_assert_int_eq(status, 1);
}

START_TEST(truncate_uninitialized_null) {
  s21_decimal a;
  s21_decimal* res = NULL;
  int status = s21_truncate(a, res);
  ck_assert_int_eq(status, 1);
}

/* ----------------- FLOOR TESTS ----------------- */

START_TEST(floor_zero_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 0, 0, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(0, 0, 0, 0, 0);

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_zero_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 0, 0, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(1, 0, 0, 0, 0);

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_nearly_zero_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 4, 1, 0, 0);  // 0.0001
  s21_decimal expected = s21_decimal_from_parts(0, 0, 0, 0, 0);

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_nearly_zero_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 4, 1, 0, 0);         // -0.0001
  s21_decimal expected = s21_decimal_from_parts(1, 0, 1, 0, 0);  // -1

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_positive_fractional) {
  s21_decimal a = s21_decimal_from_parts(0, 3, 123456, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(0, 0, 123, 0, 0);

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_negative_fractional) {
  s21_decimal a = s21_decimal_from_parts(1, 3, 123456, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(1, 0, 124, 0, 0);  // -124

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_positive_integer) {
  s21_decimal a = s21_decimal_from_parts(0, 0, 9999, 0, 0);
  s21_decimal expected = a;

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_negative_integer) {
  s21_decimal a = s21_decimal_from_parts(1, 0, 9999, 0, 0);
  s21_decimal expected = a;

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_max_decimal_max_scale) {
  s21_decimal a =
      s21_decimal_from_parts(0, 28, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);

  s21_decimal expected = s21_decimal_from_parts(0, 0, 7, 0, 0);

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_min_decimal_max_scale) {
  s21_decimal a =
      s21_decimal_from_parts(1, 28, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);

  s21_decimal expected = s21_decimal_from_parts(1, 0, 8, 0, 0);

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_max_decimal_integer) {
  s21_decimal a =
      s21_decimal_from_parts(0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);

  s21_decimal expected = a;

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_min_decimal_integer) {
  s21_decimal a =
      s21_decimal_from_parts(1, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);

  s21_decimal expected = a;

  s21_decimal res;
  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(floor_broken_service_bits) {
  s21_decimal a =
      s21_decimal_from_parts(321, 1341234312, 1234123, 231, 1234123);
  s21_decimal res;

  int status = s21_floor(a, &res);

  ck_assert_int_eq(status, 1);
}
END_TEST

/* ----------------- ROUND TESTS ----------------- */

START_TEST(round_zero_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 0, 0, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(0, 0, 0, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_zero_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 0, 0, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(1, 0, 0, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_nearly_zero_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 4, 1, 0, 0);
  s21_decimal expected = s21_decimal_get_0();

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_nearly_zero_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 4, 1, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(1, 0, 0, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_positive_fraction_low) {
  s21_decimal a = s21_decimal_from_parts(0, 1, 33, 0, 0);  // 3.3
  s21_decimal expected = s21_decimal_from_parts(0, 0, 3, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_positive_fraction_high) {
  s21_decimal a = s21_decimal_from_parts(0, 1, 38, 0, 0);  // 3.8
  s21_decimal expected = s21_decimal_from_parts(0, 0, 4, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_negative_fraction_low) {
  s21_decimal a = s21_decimal_from_parts(1, 1, 33, 0, 0);  // -3.3
  s21_decimal expected = s21_decimal_from_parts(1, 0, 3, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_negative_fraction_high) {
  s21_decimal a = s21_decimal_from_parts(1, 1, 38, 0, 0);  // -3.8
  s21_decimal expected = s21_decimal_from_parts(1, 0, 4, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_half_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 1, 35, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(0, 0, 4, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_half_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 1, 35, 0, 0);
  s21_decimal expected = s21_decimal_from_parts(1, 0, 4, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_max_decimal_max_scale) {
  s21_decimal a =
      s21_decimal_from_parts(0, 28, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);

  // truncate → 7, fraction ≈ 0.999999999, so → 8
  s21_decimal expected = s21_decimal_from_parts(0, 0, 8, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_min_decimal_max_scale) {
  s21_decimal a =
      s21_decimal_from_parts(1, 28, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);

  // truncate → -7, fraction < -7.0, so → -8
  s21_decimal expected = s21_decimal_from_parts(1, 0, 8, 0, 0);

  s21_decimal res;
  int status = s21_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(round_broken_service_bits) {
  s21_decimal a =
      s21_decimal_from_parts(321, 1341234312, 1234123, 231, 1234123);
  s21_decimal res;

  int status = s21_round(a, &res);
  ck_assert_int_eq(status, 1);
}
END_TEST

/* ----------------- BANKERS ROUND TESTS ----------------- */

START_TEST(bankers_round_half_even_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 1, 25, 0, 0);        // 2.5
  s21_decimal expected = s21_decimal_from_parts(0, 0, 2, 0, 0);  // 2

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_half_odd_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 1, 35, 0, 0);        // 3.5
  s21_decimal expected = s21_decimal_from_parts(0, 0, 4, 0, 0);  // 4

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_half_even_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 1, 25, 0, 0);        // -2.5
  s21_decimal expected = s21_decimal_from_parts(1, 0, 2, 0, 0);  // -2

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_half_odd_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 1, 35, 0, 0);        // -3.5
  s21_decimal expected = s21_decimal_from_parts(1, 0, 4, 0, 0);  // -4

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_fraction_high_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 1, 36, 0, 0);  // 3.6
  s21_decimal expected = s21_decimal_from_parts(0, 0, 4, 0, 0);

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_fraction_high_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 1, 36, 0, 0);  // -3.6
  s21_decimal expected = s21_decimal_from_parts(1, 0, 4, 0, 0);

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_fraction_low_positive) {
  s21_decimal a = s21_decimal_from_parts(0, 1, 34, 0, 0);  // 3.4
  s21_decimal expected = s21_decimal_from_parts(0, 0, 3, 0, 0);

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_fraction_low_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 1, 34, 0, 0);  // -3.3
  s21_decimal expected = s21_decimal_from_parts(1, 0, 3, 0, 0);

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_big_half) {
  s21_decimal a =
      s21_decimal_from_parts(0, 1, 0xE7FFFFFB, 0x9FD0803C, 0x033B2E3C);

  s21_decimal expected =
      s21_decimal_from_parts(0, 0, 0xE4000000, 0xDCC80CD2, 0x0052B7D2);

  s21_decimal res;
  int status = s21_bankers_round(a, &res);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(bankers_round_invalid_decimal) {
  s21_decimal a = {0};
  s21_set_exp(&a, 35);
  s21_decimal r;
  int status = s21_bankers_round(a, &r);
  ck_assert_int_eq(status, STATUS_ERROR);
}
END_TEST

int test_s21_other(void) {
  Suite* s1 = suite_create("test_s21_other");
  SRunner* sr = srunner_create(s1);
  int nf;

  /* User-specified pre-run code */

  system("mkdir -p tests/logs");
  char full_filename[BUF_SIZE];
  sprintf(full_filename, "tests/logs/%s.log", __FILE_NAME__);
  srunner_set_log(sr, full_filename);

  /* ------------------------------------------------------------- */

  TCase* tc_negate = tcase_create("negate");
  suite_add_tcase(s1, tc_negate);
  tcase_add_test(tc_negate, negate_zero_positive);
  tcase_add_test(tc_negate, negate_zero_negative);
  tcase_add_test(tc_negate, negate_bigboy);
  tcase_add_test(tc_negate, negate_big_scale_random);
  tcase_add_test(tc_negate, negate_big_scale_max);
  tcase_add_loop_test(tc_negate, negate_random, 0, N_TESTS);
  tcase_add_loop_test(tc_negate, negate_random_with_scale, 0, N_TESTS);
  tcase_add_test(tc_negate, negate_uninitialized_value);
  tcase_add_test(tc_negate, negate_null_result);

  /* ------------------------------------------------------------- */

  TCase* tc_truncate = tcase_create("truncate");
  suite_add_tcase(s1, tc_truncate);
  tcase_add_test(tc_truncate, truncate_zero_positive);
  tcase_add_test(tc_truncate, truncate_zero_negative);
  tcase_add_test(tc_truncate, truncate_no_scale);
  tcase_add_test(tc_truncate, truncate_remove_fraction);
  tcase_add_test(tc_truncate, truncate_big_scale);
  tcase_add_test(tc_truncate, truncate_only_fraction);
  tcase_add_test(tc_truncate, truncate_negative_values);
  tcase_add_test(tc_truncate, truncate_full_decimal);
  tcase_add_test(tc_truncate, truncate_full_decimal_large_scale);
  tcase_add_test(tc_truncate, truncate_not_valid_decimal);
  tcase_add_test(tc_truncate, truncate_null);
  tcase_add_test(tc_truncate, truncate_uninitialized);
  tcase_add_test(tc_truncate, truncate_uninitialized_null);

  /* ------------------------------------------------------------- */

  TCase* tc_floor = tcase_create("floor");
  suite_add_tcase(s1, tc_floor);
  tcase_add_test(tc_floor, floor_zero_positive);
  tcase_add_test(tc_floor, floor_zero_negative);
  tcase_add_test(tc_floor, floor_nearly_zero_positive);
  tcase_add_test(tc_floor, floor_nearly_zero_negative);
  tcase_add_test(tc_floor, floor_positive_fractional);
  tcase_add_test(tc_floor, floor_negative_fractional);
  tcase_add_test(tc_floor, floor_positive_integer);
  tcase_add_test(tc_floor, floor_negative_integer);
  tcase_add_test(tc_floor, floor_max_decimal_max_scale);
  tcase_add_test(tc_floor, floor_min_decimal_max_scale);
  tcase_add_test(tc_floor, floor_max_decimal_integer);
  tcase_add_test(tc_floor, floor_min_decimal_integer);
  tcase_add_test(tc_floor, floor_broken_service_bits);

  /* ------------------------------------------------------------- */

  TCase* tc_round = tcase_create("round");
  suite_add_tcase(s1, tc_round);
  tcase_add_test(tc_round, round_zero_positive);
  tcase_add_test(tc_round, round_zero_negative);
  tcase_add_test(tc_round, round_nearly_zero_positive);
  tcase_add_test(tc_round, round_nearly_zero_negative);
  tcase_add_test(tc_round, round_positive_fraction_low);
  tcase_add_test(tc_round, round_positive_fraction_high);
  tcase_add_test(tc_round, round_negative_fraction_low);
  tcase_add_test(tc_round, round_negative_fraction_high);
  tcase_add_test(tc_round, round_half_negative);
  tcase_add_test(tc_round, round_half_positive);
  tcase_add_test(tc_round, round_max_decimal_max_scale);
  tcase_add_test(tc_round, round_min_decimal_max_scale);
  tcase_add_test(tc_round, round_broken_service_bits);

  /* ------------------------------------------------------------- */

  TCase* tc_bankers = tcase_create("bankers_round");
  suite_add_tcase(s1, tc_bankers);
  tcase_add_test(tc_bankers, bankers_round_half_even_positive);
  tcase_add_test(tc_bankers, bankers_round_half_odd_positive);
  tcase_add_test(tc_bankers, bankers_round_half_even_negative);
  tcase_add_test(tc_bankers, bankers_round_half_odd_negative);
  tcase_add_test(tc_bankers, bankers_round_fraction_high_positive);
  tcase_add_test(tc_bankers, bankers_round_fraction_high_negative);
  tcase_add_test(tc_bankers, bankers_round_fraction_low_positive);
  tcase_add_test(tc_bankers, bankers_round_fraction_low_negative);
  tcase_add_test(tc_bankers, bankers_round_big_half);
  tcase_add_test(tc_bankers, bankers_round_invalid_decimal);

  /* This cases are the same as default round */
  tcase_add_test(tc_bankers, round_zero_positive);
  tcase_add_test(tc_bankers, round_zero_negative);
  tcase_add_test(tc_bankers, round_nearly_zero_positive);
  tcase_add_test(tc_bankers, round_nearly_zero_negative);
  tcase_add_test(tc_bankers, round_positive_fraction_low);
  tcase_add_test(tc_bankers, round_positive_fraction_high);
  tcase_add_test(tc_bankers, round_negative_fraction_low);
  tcase_add_test(tc_bankers, round_negative_fraction_high);
  tcase_add_test(tc_bankers, round_half_negative);
  tcase_add_test(tc_bankers, round_half_positive);
  tcase_add_test(tc_bankers, round_max_decimal_max_scale);
  tcase_add_test(tc_bankers, round_min_decimal_max_scale);
  tcase_add_test(tc_bankers, round_broken_service_bits);

  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  /* User-specified post-run code */
  return nf;
}