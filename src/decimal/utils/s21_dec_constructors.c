#include "utils.h"

s21_decimal s21_decimal_from_ints(int data1, int data2, int data3, int data4) {
  s21_decimal res = {0};
  res.bits[0] = data1;
  res.bits[1] = data2;
  res.bits[2] = data3;
  res.bits[3] = data4;
  return res;
}

s21_int256 s21_int256_from_ints(int data1, int data2, int data3, int data4,
                                int data5, int data6, int data7, int data8) {
  s21_int256 res = {0};
  res.decimals[0] = s21_decimal_from_ints(data1, data2, data3, data4);
  res.decimals[1] = s21_decimal_from_ints(data5, data6, data7, data8);
  return res;
}

s21_decimal s21_decimal_from_parts(int sign, int exp, int data1, int data2,
                                   int data3) {
  s21_decimal res = {0};
  res.bits[0] = data1;
  res.bits[1] = data2;
  res.bits[2] = data3;
  s21_set_sign(&res, sign);
  s21_set_exp(&res, exp);
  return res;
}

s21_decimal s21_rand_dec() {
  s21_decimal dst = {0};
  dst.bits[0] = rand() % 2 ? rand() : -rand();
  dst.bits[1] = rand() % 2 ? rand() : -rand();
  dst.bits[2] = rand() % 2 ? rand() : -rand();
  decimal_bit3 tmp = {0};
  tmp.parts.power = rand() % 28;
  tmp.parts.sign = rand() % 2;
  dst.bits[3] = tmp.i;
  return dst;
}

s21_decimal s21_decimal_get_0() { return s21_decimal_from_ints(0, 0, 0, 0); }
s21_decimal s21_decimal_get_1() { return s21_decimal_from_ints(1, 0, 0, 0); }
s21_decimal s21_decimal_get_2() { return s21_decimal_from_ints(2, 0, 0, 0); }
s21_decimal s21_decimal_get_3() { return s21_decimal_from_ints(3, 0, 0, 0); }
s21_decimal s21_decimal_get_4() { return s21_decimal_from_ints(4, 0, 0, 0); }
s21_decimal s21_decimal_get_5() { return s21_decimal_from_ints(5, 0, 0, 0); }
s21_decimal s21_decimal_get_6() { return s21_decimal_from_ints(6, 0, 0, 0); }
s21_decimal s21_decimal_get_7() { return s21_decimal_from_ints(7, 0, 0, 0); }
s21_decimal s21_decimal_get_8() { return s21_decimal_from_ints(8, 0, 0, 0); }
s21_decimal s21_decimal_get_9() { return s21_decimal_from_ints(9, 0, 0, 0); }
s21_decimal s21_decimal_get_10() { return s21_decimal_from_ints(10, 0, 0, 0); }
s21_decimal s21_decimal_get_max() {
  return s21_decimal_from_parts(0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
}
s21_decimal s21_decimal_get_0_5() {
  return s21_decimal_from_parts(0, 1, 0x00000005, 0, 0);
}
s21_decimal s21_decimal_get_inf() {
  s21_decimal result = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x7FFFFFFF}};
  return result;
}