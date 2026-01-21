#ifndef S21_DECIMAL_BINARY_H_
#define S21_DECIMAL_BINARY_H_

#include "../types.h"
#include "../utils/utils.h"

int s21_set_bit(int x, int index);
int s21_clear_bit(int x, int index);
int s21_insert_bit(int x, int index, int bit);
int s21_get_bit(int x, int index);
int s21_decimal_binary_clz(s21_decimal x);

s21_decimal s21_decimal_shift(s21_decimal value, int shift);
s21_int256 s21_int256_shift(s21_int256 decimal, int shift);

s21_decimal s21_decimal_or(s21_decimal value_1, s21_decimal value_2);
s21_decimal s21_decimal_and(s21_decimal value_1, s21_decimal value_2);
s21_decimal s21_decimal_xor(s21_decimal value_1, s21_decimal value_2);
s21_decimal s21_decimal_not(s21_decimal value);

int s21_is_decimal_binary_equal_zero(s21_decimal value);
int s21_decimal_binary_compare(s21_decimal value1, s21_decimal value2);
int s21_int256_binary_compare(s21_int256 value1, s21_int256 value2);

s21_decimal s21_decimal_binary_add(s21_decimal value_1, s21_decimal value_2);
s21_int256 s21_int256_binary_add(s21_int256 value_1l, s21_int256 value_2l);

s21_decimal s21_decimal_binary_sub(s21_decimal value1, s21_decimal value2);
s21_int256 s21_int256_binary_sub(s21_int256 value1, s21_int256 value2);

s21_int256 s21_decimal_binary_mul(s21_decimal value_1, s21_decimal value_2);
s21_int256 s21_decimal_binary_mul_long(s21_int256 a, s21_decimal b);
void reduce_scale_with_rounding(s21_int256* num, int* scale);

s21_decimal s21_decimal_binary_div(s21_decimal value_1, s21_decimal value_2,
                                   s21_decimal* remainder);
int s21_int256_div10(s21_int256* num, int* remainder);

#endif