#include "test_s21_floats.h"

/* ----------------- INTS TESTS ----------------- */

START_TEST(dec_to_int) {
  srand(time(NULL) + _i);
  int sign = rand() % 2;
  s21_decimal a = s21_decimal_from_ints(rand(), 0, 0, 0);
  s21_set_sign(&a, sign);
  int exp = _i % DECIMAL_MAX_EXP;
  s21_set_exp(&a, exp);

  int dst;
  int status = s21_from_decimal_to_int(a, &dst);

  int result = ((status == OK) && (abs(dst) == a.bits[0] / (int)pow(10, exp)) &&
                (dst ? s21_get_bit(dst, 31) == sign : 1));
  char buf1[BUF_SIZE] = {0};

  sprintf(buf1, "%d", dst);
  s21_decimal dec_dst = s21_decimal_from_ints(dst, 0, 0, 0);
  ck_assert_msg(result, "%s\n",
                s21_print_log_unary_op(buf1, a, "to_int", dec_dst, status, 0));
}
END_TEST

START_TEST(dec_to_int_overflow) {
  srand(time(NULL) + _i);
  s21_decimal a = s21_rand_dec();
  s21_set_exp(&a, rand() % 10);
  a = rand() % 5 ? s21_decimal_from_ints(0, 0, 2345, 0) : a;
  a = rand() % 5 ? s21_decimal_from_ints(0, 2436235, 0, 0) : a;
  a = rand() % 5 ? s21_decimal_from_ints(~0u, 0, 0, 0) : a;
  int dst;
  int status = s21_from_decimal_to_int(a, &dst);

  int result = (status == ERROR && dst == 0);
  char buf1[BUF_SIZE] = {0};

  sprintf(buf1, "%d", dst);
  s21_decimal dec_dst = s21_decimal_from_ints(dst, 0, 0, 0);
  ck_assert_msg(result, "%s\n",
                s21_print_log_unary_op(buf1, a, "to_int", dec_dst, status, 0));
}
END_TEST

START_TEST(from_decimal_to_int_overflow_low) {
  s21_decimal a = s21_decimal_from_parts(0, 0, 0xFFFFFFFF, 0, 0);
  int dst = 0;

  int status = s21_from_decimal_to_int(a, &dst);
  ck_assert_int_eq(status, ERROR);
}
END_TEST

START_TEST(from_decimal_to_int_overflow_mid) {
  s21_decimal a = s21_decimal_from_parts(0, 0, 1, 1, 0);
  int dst = 0;

  int status = s21_from_decimal_to_int(a, &dst);
  ck_assert_int_eq(status, ERROR);
}
END_TEST

START_TEST(from_decimal_to_int_overflow_high) {
  s21_decimal a = s21_decimal_from_parts(0, 0, 0, 0, 1);
  int dst = 0;

  int status = s21_from_decimal_to_int(a, &dst);
  ck_assert_int_eq(status, ERROR);
}
END_TEST

START_TEST(from_decimal_to_int_overflow_negative) {
  s21_decimal a = s21_decimal_from_parts(1, 0, 0xFFFFFFFF, 1, 0);
  int dst = 0;

  int status = s21_from_decimal_to_int(a, &dst);
  ck_assert_int_eq(status, ERROR);
}
END_TEST

START_TEST(dec_to_int_null) {
  int status = s21_from_decimal_to_int(s21_decimal_from_ints(0, 0, 0, 0), NULL);
  ck_assert_int_eq(status, ERROR);
}
END_TEST

START_TEST(int_to_dec) {
  s21_int_to_decimal_data data[] = S21_INT_TO_DECIMAL_DATA;
  s21_decimal dst;
  int status = s21_from_int_to_decimal(data[_i].src, &dst);
  int result = status == data[_i].status &&
               memcmp(&dst, &data[_i].expected, sizeof(dst)) == 0;
  ck_assert_msg(result,
                "\n%-16s %d\n"
                "%-16s %d\n"
                "%-16s %d\n"
                "%-16s %x\t%x\t%x\t%x\n"
                "%-16s %x\t%x\t%x\t%x\n",
                "src", data[_i].src, "status", status, "expected status",
                data[_i].status, "dst", dst.bits[0], dst.bits[1], dst.bits[2],
                dst.bits[3], "expected dst", data[_i].expected.bits[0],
                data[_i].expected.bits[1], data[_i].expected.bits[2],
                data[_i].expected.bits[3]);
}
END_TEST

START_TEST(int_to_dec_null) {
  int status = s21_from_int_to_decimal(0, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

/* ----------------- FROM FLOATS TESTS ----------------- */

START_TEST(test_float_to_decimal_positive) {
  float value = 123.456f;
  s21_decimal result;
  s21_decimal expected = {{123456, 0, 0, 3 << SCALE_SHIFT}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_negative) {
  float value = -123.456f;
  s21_decimal result;
  s21_decimal expected = {{123456, 0, 0, (3 << SCALE_SHIFT) | SIGN_MASK}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_zero) {
  float value = 0.0f;
  s21_decimal result;
  s21_decimal expected = {{0, 0, 0, 0}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_small_number) {
  float value = 1e-6f;
  s21_decimal result;
  s21_decimal expected = {{1, 0, 0, 6 << SCALE_SHIFT}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_too_small) {
  float value = 1e-40f;
  s21_decimal result;
  s21_decimal expected = {{0, 0, 0, 0}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_rounding) {
  float value = 123.456789f;
  s21_decimal result;
  s21_decimal expected = {{12345679, 0, 0, 5 << SCALE_SHIFT}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_max_overflow) {
  float value = 1e38f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
  ck_assert_float_eq(result.bits[0], 0.0f);
}
END_TEST

START_TEST(test_float_to_decimal_nan) {
  float value = NAN;
  s21_decimal result = s21_decimal_get_0();
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_inf) {
  float value = INFINITY;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_negative_inf) {
  float value = -INFINITY;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_one) {
  float value = 1.0f;
  s21_decimal result;
  s21_decimal expected = {{1, 0, 0, 0}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_fraction_repeat) {
  float value = 0.1f;
  s21_decimal result;
  s21_decimal expected = {{1, 0, 0, 1 << SCALE_SHIFT}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_null) {
  float value = 0;
  int status = s21_from_float_to_decimal(value, NULL);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_max_overflow_boundary) {
  float value = 79228167791897854723898736640.0f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_max_overflow_negative) {
  float value = -79228167791897854723898736640.0f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_scale_overflow) {
  float value = 1.23456789e-20f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
}
END_TEST

START_TEST(test_float_to_decimal_exp_out_of_range) {
  float value = 1e-40f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_exp_too_large) {
  float value = 1e30f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_trailing_zeros) {
  float value = 1.23f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
}
END_TEST

START_TEST(test_float_to_decimal_negative_zero) {
  float value = -0.0f;
  s21_decimal result;
  s21_decimal expected = {{0, 0, 0, 0}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_min_boundary) {
  float value = 1e-29f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_float_to_decimal_precision_loss) {
  float value = 123.4567f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
}
END_TEST

START_TEST(test_float_to_decimal_power_of_ten) {
  float value = 1000.0f;
  s21_decimal result;
  s21_decimal expected = {{1000, 0, 0, 0}};
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_float_to_decimal_rounds_to_zero) {
  float value = 1e-30f;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

/* ----------------- TO FLOATS TESTS ----------------- */

START_TEST(test_decimal_to_float_positive) {
  s21_decimal value = {{123456, 0, 0, 0}};
  float result;
  float expected = 123456.0;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_float_eq(result, expected);
}
END_TEST

START_TEST(test_decimal_to_float_negative) {
  s21_decimal value = {{123456, 0, 0, SIGN_MASK}};
  float result;
  float expected = -123456.0;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_float_eq(result, expected);
}
END_TEST

START_TEST(test_decimal_to_float_with_scale) {
  s21_decimal value = {{123456, 0, 0, 3 << SCALE_SHIFT}};
  float result;
  float expected = 123.456;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_float_eq(result, expected);
}
END_TEST

START_TEST(test_decimal_to_float_zero) {
  s21_decimal value = {{0, 0, 0, 0}};
  float result;
  float expected = 0.0;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_float_eq(result, expected);
}
END_TEST

START_TEST(test_decimal_to_float_large_number) {
  s21_decimal value = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 29 << SCALE_SHIFT}};
  float result;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_decimal_to_float_max_scale) {
  s21_decimal value = {{1, 0, 0, 28 << SCALE_SHIFT}};
  float result;
  float expected = 1e-28;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_float_eq(result, expected);
}
END_TEST

START_TEST(test_decimal_to_float_too_small) {
  s21_decimal value = {{1, 0, 0, 30 << SCALE_SHIFT}};
  float result;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_decimal_to_float_fraction) {
  s21_decimal value = {{1, 0, 0, 1 << SCALE_SHIFT}};
  float result;
  float expected = 0.1f;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_float_eq(result, expected);
}
END_TEST

START_TEST(test_decimal_to_float_negative_fraction) {
  s21_decimal value = {{1, 0, 0, (1 << SCALE_SHIFT) | SIGN_MASK}};
  float result;
  float expected = -0.1f;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_float_eq(result, expected);
}
END_TEST

START_TEST(test_decimal_to_float_nan) {
  float value = NAN;
  s21_decimal result = s21_decimal_get_0();
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_decimal_to_float_inf) {
  float value = INFINITY;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_decimal_to_float_negative_inf) {
  float value = -INFINITY;
  s21_decimal result;
  int status = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_decimal_to_float_null) {
  s21_decimal src;
  int status = s21_from_decimal_to_float(src, NULL);
  ck_assert_int_eq(status, CONVERSION_ERROR);
}
END_TEST

START_TEST(test_decimal_to_float_infinite) {
  s21_decimal value = {
      .bits = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}};
  float result;
  int status = s21_from_decimal_to_float(value, &result);
}
END_TEST

START_TEST(test_decimal_to_float_near_min) {
  s21_decimal value = {{1, 0, 0, 28 << SCALE_SHIFT}};
  float result;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
  ck_assert_float_eq_tol(result, 1e-28f, 1e-30f);
}
END_TEST

START_TEST(test_decimal_to_float_near_max) {
  // Число чуть меньше MAX_FLOAT_TO_CONVERT (1e28)
  s21_decimal value = {{9999999, 0, 0, 0}};  // Можно подобрать значение
  float result;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_OK);
}
END_TEST

START_TEST(test_decimal_to_float_invalid_scale) {
  s21_decimal value = {{123, 0, 0, 29 << SCALE_SHIFT}};
  float result;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
  ck_assert_float_eq(result, 0.0f);
}
END_TEST

START_TEST(test_decimal_to_float_underflow_negative) {
  s21_decimal value = {{1, 0, 0, (29 << SCALE_SHIFT) | SIGN_MASK}};
  float result;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
  ck_assert_float_eq(result, 0.0f);
}
END_TEST

START_TEST(test_decimal_to_float_underflow) {
  s21_decimal value = {{1, 0, 0, 29 << SCALE_SHIFT}};
  float result;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
  ck_assert_float_eq(result, 0.0f);
}
END_TEST

START_TEST(test_decimal_to_float_overflow) {
  s21_decimal value = {
      .bits = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}};
  float result;
  int status = s21_from_decimal_to_float(value, &result);
  ck_assert_int_eq(status, CONVERSION_ERROR);
  ck_assert_float_eq(result, 0.0f);
}
END_TEST

int test_s21_convertors(void) {
  Suite* s1 = suite_create("test_s21_convertors");

  TCase* tc1_0 = tcase_create("dec_to_int");
  TCase* tc1_1 = tcase_create("int_to_dec");
  TCase* tc1_2 = tcase_create("garbage_floats");
  TCase* tc_from_floats = tcase_create("from_floats");
  TCase* tc_to_floats = tcase_create("to_floats");

  SRunner* sr = srunner_create(s1);
  int nf;

  /* User-specified pre-run code */

  system("mkdir -p tests/logs");
  char full_filename[BUF_SIZE];
  sprintf(full_filename, "tests/logs/%s.log", __FILE_NAME__);
  srunner_set_log(sr, full_filename);

  suite_add_tcase(s1, tc1_0);
  tcase_add_loop_test(tc1_0, dec_to_int, 0, N_TESTS);
  tcase_add_loop_test(tc1_0, dec_to_int_overflow, 0, N_TESTS);
  tcase_add_test(tc1_0, dec_to_int_null);
  tcase_add_test(tc1_0, from_decimal_to_int_overflow_low);
  tcase_add_test(tc1_0, from_decimal_to_int_overflow_mid);
  tcase_add_test(tc1_0, from_decimal_to_int_overflow_high);
  tcase_add_test(tc1_0, from_decimal_to_int_overflow_negative);

  suite_add_tcase(s1, tc1_1);
  tcase_add_loop_test(tc1_1, int_to_dec, 0, 10);
  tcase_add_test(tc1_1, int_to_dec_null);

  suite_add_tcase(s1, tc_from_floats);
  tcase_add_test(tc_from_floats, test_float_to_decimal_positive);
  tcase_add_test(tc_from_floats, test_float_to_decimal_negative);
  tcase_add_test(tc_from_floats, test_float_to_decimal_zero);
  tcase_add_test(tc_from_floats, test_float_to_decimal_small_number);
  tcase_add_test(tc_from_floats, test_float_to_decimal_too_small);
  tcase_add_test(tc_from_floats, test_float_to_decimal_rounding);
  tcase_add_test(tc_from_floats, test_float_to_decimal_max_overflow);
  tcase_add_test(tc_from_floats, test_float_to_decimal_nan);
  tcase_add_test(tc_from_floats, test_float_to_decimal_inf);
  tcase_add_test(tc_from_floats, test_float_to_decimal_negative_inf);
  tcase_add_test(tc_from_floats, test_float_to_decimal_one);
  tcase_add_test(tc_from_floats, test_float_to_decimal_fraction_repeat);
  tcase_add_test(tc_from_floats, test_float_to_decimal_null);
  tcase_add_test(tc_from_floats, test_float_to_decimal_max_overflow_boundary);
  tcase_add_test(tc_from_floats, test_float_to_decimal_max_overflow_negative);
  tcase_add_test(tc_from_floats, test_float_to_decimal_scale_overflow);
  tcase_add_test(tc_from_floats, test_float_to_decimal_exp_out_of_range);
  tcase_add_test(tc_from_floats, test_float_to_decimal_exp_too_large);
  tcase_add_test(tc_from_floats, test_float_to_decimal_trailing_zeros);
  tcase_add_test(tc_from_floats, test_float_to_decimal_negative_zero);
  tcase_add_test(tc_from_floats, test_float_to_decimal_min_boundary);
  tcase_add_test(tc_from_floats, test_float_to_decimal_precision_loss);
  tcase_add_test(tc_from_floats, test_float_to_decimal_power_of_ten);
  tcase_add_test(tc_from_floats, test_float_to_decimal_rounds_to_zero);

  suite_add_tcase(s1, tc_to_floats);
  tcase_add_test(tc_to_floats, test_decimal_to_float_positive);
  tcase_add_test(tc_to_floats, test_decimal_to_float_negative);
  tcase_add_test(tc_to_floats, test_decimal_to_float_with_scale);
  tcase_add_test(tc_to_floats, test_decimal_to_float_zero);
  tcase_add_test(tc_to_floats, test_decimal_to_float_large_number);
  tcase_add_test(tc_to_floats, test_decimal_to_float_max_scale);
  tcase_add_test(tc_to_floats, test_decimal_to_float_too_small);
  tcase_add_test(tc_to_floats, test_decimal_to_float_fraction);
  tcase_add_test(tc_to_floats, test_decimal_to_float_negative_fraction);
  tcase_add_test(tc_to_floats, test_decimal_to_float_null);
  tcase_add_test(tc_to_floats, test_float_to_decimal_nan);
  tcase_add_test(tc_to_floats, test_float_to_decimal_inf);
  tcase_add_test(tc_to_floats, test_float_to_decimal_negative_inf);
  tcase_add_test(tc_to_floats, test_decimal_to_float_overflow);
  tcase_add_test(tc_to_floats, test_decimal_to_float_underflow);
  tcase_add_test(tc_to_floats, test_decimal_to_float_underflow_negative);
  tcase_add_test(tc_to_floats, test_decimal_to_float_invalid_scale);
  tcase_add_test(tc_to_floats, test_decimal_to_float_near_max);
  tcase_add_test(tc_to_floats, test_decimal_to_float_near_min);

  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  /* User-specified post-run code */
  return nf;
}
