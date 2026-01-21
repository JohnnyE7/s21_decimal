#include "comparison.h"

int s21_is_number_zero(s21_decimal value) {
  return !(value.bits[0] | value.bits[1] | value.bits[2]);
}

/**
 * @brief буквально is less
 *
 * Выполняет сравнение двух значений s21_decimal с учётом знака и scale.
 *
 * 1. посмотреть знак и вернуть результат если знаки разные
 *
 * 2. Нормализовать value_1 и value_2
 *
 * 3. Если оба значения отрицательные - сравнить модули и инвертировать
 * результат
 *
 * 4. Если оба значения неотрицательные - сравнить мантиссы по старшим битам.
 *
 * @param value_1 Первое число для сравнения.
 * @param value_2 Второе число для сравнения.
 * @return int Возвращает 1, если value_1 < value_2, иначе 0.
 */
int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  int result = COMPARISON_FALSE;
  if (s21_is_number_zero(value_1) && s21_is_number_zero(value_2)) {
    result = COMPARISON_FALSE;
  } else {
    s21_level_result leveled = s21_decimal_leveling(value_1, value_2);
    int sign1 = leveled.sign_a;
    int sign2 = leveled.sign_b;
    if (sign1 != sign2) {
      result = (sign1 > sign2) ? COMPARISON_TRUE : COMPARISON_FALSE;
    } else {
      int compare_result = s21_int256_binary_compare(leveled.a, leveled.b);
      if (sign1 == 1) {
        result = (compare_result == 1) ? COMPARISON_TRUE : COMPARISON_FALSE;
      } else {
        result = (compare_result == -1) ? COMPARISON_TRUE : COMPARISON_FALSE;
      }
    }
  }
  return result;
}