#include "../s21_decimal_tests.h"

/*
Эта функция обрабатывает все статусы в тестах.

Аргументы:
 - status — то, что вернула операция
 - a, b, res — участвующие числа
 - expected — если NULL → значит нет эталона (например, в тесте просто проверка
переполнения)

Пример использования:
 - decimal_add_self
int status = s21_add(a, a, &res);
int result = s21_validate_status(status, a, a, res, &doubled);

 - decimal_add_overflow
int status = s21_add(max, one, &res);
int result = s21_validate_status(status, max, one, res, NULL);

 - decimal_mul_zero
int status = s21_mul(a, b, &res);
int result = s21_validate_status(status, a, b, res, &expected_zero);
*/

int s21_validate_status(int status, s21_decimal a, s21_decimal b,
                        s21_decimal res, s21_decimal* expected) {
  int result = 0;

  if (status == OK) {
    if (expected) {
      result = s21_is_equal(res, *expected) && s21_is_valid_decimal(res);
    } else {
      result = s21_is_valid_decimal(res);
    }
  } else if (status == TOO_SMALL) {
    result = !s21_is_valid_decimal(res) && s21_get_sign(res);
  } else if (status == TOO_BIG) {
    result = !s21_is_valid_decimal(res) && !s21_get_sign(res);
  } else {
    result = 0;
  }

  return result;
}
