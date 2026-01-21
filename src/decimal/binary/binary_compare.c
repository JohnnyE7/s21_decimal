#include "binary.h"

/**
 * @brief Бинарное сравние s21_decimal с нулем
 *      0 - не равно нулю
 *      1 - равно нулю
 *
 * @param value
 * @return int
 */
int s21_is_decimal_binary_equal_zero(s21_decimal value) {
  return !(value.bits[0] | value.bits[1] | value.bits[2] | value.bits[3]);
}

/**
 * @brief Сравнивает compares two decimal values and returns an integer
 *      0 if the first decimal is equal to the second decimal.
 *      1 if the first decimal is greater than the second decimal.
 *     -1 if the first decimal is less than the second decimal.
 */
int s21_decimal_binary_compare(s21_decimal value1, s21_decimal value2) {
  int res = 0;
  for (int i = MAX_BITS / MAX_BLOCK_BITS - 1; i >= 0; i--) {
    if (value1.bits[i] != value2.bits[i]) {
      if ((unsigned int)value1.bits[i] > (unsigned int)value2.bits[i])
        res = 1;
      else
        res = -1;
      break;
    }
  }
  return res;
}

int s21_int256_binary_compare(s21_int256 value1, s21_int256 value2) {
  int res = 0;

  for (int i = 3; i >= 0 && res == 0; i--) {
    if (value1.decimals[1].bits[i] != value2.decimals[1].bits[i]) {
      if ((unsigned)value1.decimals[1].bits[i] >
          (unsigned)value2.decimals[1].bits[i]) {
        res = 1;
      } else {
        res = -1;
      }
    }
  }

  for (int i = 3; i >= 0 && res == 0; i--) {
    if (value1.decimals[0].bits[i] != value2.decimals[0].bits[i]) {
      if ((unsigned)value1.decimals[0].bits[i] >
          (unsigned)value2.decimals[0].bits[i]) {
        res = 1;
      } else {
        res = -1;
      }
    }
  }

  return res;
}
