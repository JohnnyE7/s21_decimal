#include "comparison.h"

/**
 * @brief проверка, является ли value_1 строго больше value_2
 *
 * @param value_1 левый операнд
 * @param value_2 правый операнд
 * @return int 1 - если value_1 > value_2, 0 - иначе
 */
int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_less(value_2, value_1);
}

/**
 * @brief проверка, является ли value_1 меньше ИЛИ РАВЕН value_2
 *
 *
 * @param value_1 левый операнд
 * @param value_2 правый операнд
 * @return int 1 - если value_1 <= value_2, 0 - иначе
 */
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_greater(value_1, value_2);
}

/**
 * @brief проверка, является ли value_1 больше ИЛИ РАВЕН value_2
 *
 *
 * @param value_1 левый операнд
 * @param value_2 правый операнд
 * @return int 1 - если value_1 >= value_2, 0 - иначе
 */
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_less(value_1, value_2);
}

/**
 * @brief проверка, являются ли числа НЕ равными
 *
 *
 * @param value_1 левый операнд
 * @param value_2 правый операнд
 * @return int 1 - если value_1 != value_2, 0 - если равны
 */
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_less(value_1, value_2) || s21_is_greater(value_1, value_2);
}