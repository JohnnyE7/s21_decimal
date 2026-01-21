#ifndef S21_DECIMAL_TESTS_H_
#define S21_DECIMAL_TESTS_H_

#include <check.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_decimal.h"

#define BUF_SIZE 512

#define N_TESTS 20

int test_decimal_binary(void);
int test_s21_arithmetics(void);
int test_s21_comparison(void);
int test_s21_other(void);
int test_s21_is_less(void);
int test_comparison_functions(void);

int s21_validate_status(int status, s21_decimal a, s21_decimal b,
                        s21_decimal res, s21_decimal *expected);
int test_s21_convertors(void);

#endif /* S21_DECIMAL_TESTS_H_ */