#ifndef S21_DECIMAL_ARITHMETICS_H_
#define S21_DECIMAL_ARITHMETICS_H_

#include "../binary/binary.h"
#include "../other/other.h"
#include "../types.h"
#include "../utils/utils.h"

#define OK 0
#define TOO_BIG 1
#define TOO_SMALL 2
#define DIV_BY_ZERO 3

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);

#endif