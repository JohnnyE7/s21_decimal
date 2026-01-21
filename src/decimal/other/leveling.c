#include "other.h"
// Сохранять степень и знак в int
// Занулять биты степени и знака
// Приравнивать s21_int256 переменные к нашим децималам (лонговый дец от
// переполнения в промежуточных результатах) Произвести нормализацию с помощью
// бинарных операций Останутся два нормализованных s21_int256 числа
s21_level_result s21_decimal_leveling(s21_decimal v1, s21_decimal v2) {
  s21_level_result out = {0};
  out.sign_a = s21_get_sign(v1);
  out.sign_b = s21_get_sign(v2);
  int exp1 = s21_get_exp(v1);
  int exp2 = s21_get_exp(v2);

  v1.bits[3] = 0;
  v2.bits[3] = 0;

  s21_set_exp(&v1, 0);
  s21_set_exp(&v2, 0);
  s21_set_sign(&v1, 0);
  s21_set_sign(&v2, 0);
  out.a = s21_128_to_256(v1);
  out.b = s21_128_to_256(v2);
  if (exp1 > exp2) {
    int diff = exp1 - exp2;
    for (int i = 0; i < diff; i++)
      out.b = s21_decimal_binary_mul_long(out.b, s21_decimal_get_10());
    out.exp = exp1;
  } else {
    int diff = exp2 - exp1;
    for (int i = 0; i < diff; i++)
      out.a = s21_decimal_binary_mul_long(out.a, s21_decimal_get_10());
    out.exp = exp2;
  }
  return out;
}