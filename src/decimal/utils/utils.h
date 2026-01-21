#ifndef S21_DECIMAL_UTILS_H_
#define S21_DECIMAL_UTILS_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../types.h"

#define BUF_SIZE 512

s21_decimal s21_rand_dec();
int s21_is_valid_decimal(s21_decimal value);

void s21_print_binary(s21_union_decimal value, int is_struct);
char* s21_sprint_binary(char* dst, s21_union_decimal value, int is_struct);
char* s21_sprint_binary_long(char* dst, s21_int256 value, int is_struct);
void s21_print_binary_long(s21_int256 value);
void s21_print_decimal(s21_decimal value);
char* s21_print_log_binary_op_omni(char* dst, s21_union_decimal a, char* op,
                                   s21_union_decimal b, s21_union_decimal res,
                                   int status, int is_struct);
#define s21_print_log_binary_op(dst, a, op, b, res, status, is_struct)       \
  s21_print_log_binary_op_omni(dst, (s21_union_decimal)a, op,                \
                               (s21_union_decimal)b, (s21_union_decimal)res, \
                               status, is_struct)
char* s21_print_log_unary_op_omni(char* dst, s21_union_decimal a, char* op,
                                  s21_union_decimal res, int status,
                                  int is_struct);
#define s21_print_log_unary_op(dst, a, op, res, status, is_struct) \
  s21_print_log_unary_op_omni(dst, (s21_union_decimal)a, op,       \
                              (s21_union_decimal)res, status, is_struct)

int s21_set_sign(s21_decimal* value, int sign);
int s21_set_exp(s21_decimal* value, int exp);

int s21_get_sign(s21_decimal value);
int s21_get_exp(s21_decimal value);
int s21_get_first_unused_bits(s21_decimal value);
int s21_get_second_unused_bits(s21_decimal value);

void s21_null_service_bits(s21_decimal* value);

s21_decimal s21_decimal_from_ints(int data1, int data2, int data3, int data4);
s21_int256 s21_int256_from_ints(int data1, int data2, int data3, int data4,
                                int data5, int data6, int data7, int data8);
s21_decimal s21_decimal_from_parts(int sign, int exp, int data1, int data2,
                                   int data3);

s21_decimal s21_decimal_get_0();
s21_decimal s21_decimal_get_1();
s21_decimal s21_decimal_get_2();
s21_decimal s21_decimal_get_3();
s21_decimal s21_decimal_get_4();
s21_decimal s21_decimal_get_5();
s21_decimal s21_decimal_get_6();
s21_decimal s21_decimal_get_7();
s21_decimal s21_decimal_get_8();
s21_decimal s21_decimal_get_9();
s21_decimal s21_decimal_get_10();
s21_decimal s21_decimal_get_max();
s21_decimal s21_decimal_get_0_5();

s21_decimal s21_decimal_get_ten_power(int power);

s21_decimal s21_256_to_128(s21_int256 a);
s21_int256 s21_128_to_256(s21_decimal a);

#endif  // S21_DECIMAL_UTILS_H_