#include "binary.h"

s21_decimal s21_decimal_or(s21_decimal value_1, s21_decimal value_2) {
  s21_decimal result = {0};
  result.bits[0] = value_1.bits[0] | value_2.bits[0];
  result.bits[1] = value_1.bits[1] | value_2.bits[1];
  result.bits[2] = value_1.bits[2] | value_2.bits[2];
  result.bits[3] = value_1.bits[3] | value_2.bits[3];
  return result;
}

s21_decimal s21_decimal_and(s21_decimal value_1, s21_decimal value_2) {
  s21_decimal result = {0};
  result.bits[0] = value_1.bits[0] & value_2.bits[0];
  result.bits[1] = value_1.bits[1] & value_2.bits[1];
  result.bits[2] = value_1.bits[2] & value_2.bits[2];
  result.bits[3] = value_1.bits[3] & value_2.bits[3];
  return result;
}

s21_decimal s21_decimal_xor(s21_decimal value_1, s21_decimal value_2) {
  s21_decimal result = {0};
  result.bits[0] = value_1.bits[0] ^ value_2.bits[0];
  result.bits[1] = value_1.bits[1] ^ value_2.bits[1];
  result.bits[2] = value_1.bits[2] ^ value_2.bits[2];
  result.bits[3] = value_1.bits[3] ^ value_2.bits[3];
  return result;
}

s21_decimal s21_decimal_not(s21_decimal value) {
  s21_decimal result = {0};
  result.bits[0] = ~value.bits[0];
  result.bits[1] = ~value.bits[1];
  result.bits[2] = ~value.bits[2];
  result.bits[3] = ~value.bits[3];
  return result;
}