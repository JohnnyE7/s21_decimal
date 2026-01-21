#ifndef TEST_S21_INT_TO_DECIMAL_H
#define TEST_S21_INT_TO_DECIMAL_H

#include "../s21_decimal_tests.h"

typedef struct {
  int src;
  s21_decimal expected;
  int status;
} s21_int_to_decimal_data;

#define S21_INT_TO_DECIMAL_DATA               \
  {{0, {0, 0, 0, 0x00000000}, 0},             \
   {1, {1, 0, 0, 0x00000000}, 0},             \
   {2, {2, 0, 0, 0x00000000}, 0},             \
   {3, {3, 0, 0, 0x00000000}, 0},             \
   {-1, {1, 0, 0, 0x80000000}, 0},            \
   {-2, {2, 0, 0, 0x80000000}, 0},            \
   {-3, {3, 0, 0, 0x80000000}, 0},            \
   {INT_MAX, {INT_MAX, 0, 0, 0x00000000}, 0}, \
   {INT_MIN, {INT_MIN, 0, 0, 0x80000000}, 0}, \
   {0, {0, 0, 0, 0x00000000}, 0}}

#endif /* TEST_S21_INT_TO_DECIMAL_H */
