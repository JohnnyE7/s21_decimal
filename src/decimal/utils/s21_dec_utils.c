#include "utils.h"

int s21_is_valid_decimal(s21_decimal value) {
  int res = 1;
  if ((unsigned int)s21_get_exp(value) > DECIMAL_MAX_EXP) res = 0;
  if (s21_get_first_unused_bits(value) != 0) res = 0;
  if (s21_get_second_unused_bits(value) != 0) res = 0;
  return res;
}

int s21_set_sign(s21_decimal* value, int sign) {
  decimal_bit3 bit3;
  bit3.i = value->bits[3];
  bit3.parts.sign = sign;
  value->bits[3] = bit3.i;
  return 0;
}

int s21_set_exp(s21_decimal* value, int exp) {
  decimal_bit3 bit3;
  bit3.i = value->bits[3];
  bit3.parts.power = exp;
  value->bits[3] = bit3.i;
  return 0;
}

int s21_get_sign(s21_decimal value) {
  decimal_bit3 bit3;
  bit3.i = value.bits[3];
  return bit3.parts.sign;
}

int s21_get_exp(s21_decimal value) {
  decimal_bit3 bit3;
  bit3.i = value.bits[3];
  return bit3.parts.power;
}

int s21_get_first_unused_bits(s21_decimal value) {
  decimal_bit3 bit3;
  bit3.i = value.bits[3];
  return bit3.parts.empty1;
}

int s21_get_second_unused_bits(s21_decimal value) {
  decimal_bit3 bit3;
  bit3.i = value.bits[3];
  return bit3.parts.empty2;
}

void s21_null_service_bits(s21_decimal* value) { value->bits[3] = 0; }

s21_decimal s21_256_to_128(s21_int256 a) { return a.decimals[0]; }

s21_int256 s21_128_to_256(s21_decimal a) {
  s21_int256 res = {0};
  res.decimals[0] = a;
  return res;
}
