#include "binary.h"

int s21_shift_one_left(unsigned int block, int* save_bit) {
  unsigned int res = block << 1;
  // res = s21_insert_bit(res, 0, *save_bit);
  *save_bit = s21_get_bit(block, MAX_BLOCK_BITS - 1);
  return res;
}

int s21_shift_one_right(unsigned int block, int* save_bit) {
  unsigned int res = block >> 1;
  *save_bit = s21_get_bit(block, 0);
  return res;
}

s21_decimal s21_decimal_shift_one(s21_decimal decimal, int direction,
                                  int* last_bit) {
  s21_decimal res = decimal;
  if (direction) {
    for (int j = 0; j < 4; j++) {
      res.bits[j] = s21_shift_one_right(res.bits[j], last_bit);
      if (j != 0)
        res.bits[j - 1] =
            s21_insert_bit(res.bits[j - 1], MAX_BLOCK_BITS - 1, *last_bit);
    }
  } else {
    for (int j = 3; j >= 0; j--) {
      res.bits[j] = s21_shift_one_left(res.bits[j], last_bit);
      if (j != 3)
        res.bits[j + 1] = s21_insert_bit(res.bits[j + 1], 0, *last_bit);
    }
  }
  return res;
}

s21_int256 s21_int256_shift_one(s21_int256 decimal, int direction,
                                int* last_bit) {
  s21_int256 res = decimal;

  if (direction) {
    int carry_bit_from_high = s21_get_bit(res.decimals[1].bits[0], 0);

    int temp_last_bit = 0;
    res.decimals[0] =
        s21_decimal_shift_one(res.decimals[0], direction, &temp_last_bit);
    *last_bit = temp_last_bit;

    int temp_last_bit_high = 0;
    res.decimals[1] =
        s21_decimal_shift_one(res.decimals[1], direction, &temp_last_bit_high);
    res.decimals[0].bits[3] = s21_insert_bit(
        res.decimals[0].bits[3], MAX_BLOCK_BITS - 1, carry_bit_from_high);

  } else {
    int carry_bit_from_low =
        s21_get_bit(res.decimals[0].bits[3], MAX_BLOCK_BITS - 1);
    int temp_last_bit = 0;
    res.decimals[1] =
        s21_decimal_shift_one(res.decimals[1], direction, &temp_last_bit);
    *last_bit = temp_last_bit;

    int temp_last_bit_low = 0;
    res.decimals[0] =
        s21_decimal_shift_one(res.decimals[0], direction, &temp_last_bit_low);

    res.decimals[1].bits[0] =
        s21_insert_bit(res.decimals[1].bits[0], 0, carry_bit_from_low);
  }

  return res;
}

/**
 * @brief Сдвигает число типа s21_decimal на shift позиций
 * shift > 0 - сдвиг вправо
 * shift < 0 - сдвиг влево
 *
 * @param decimal
 * @param shift
 * @param last_bit
 * @return s21_decimal
 */
s21_decimal s21_decimal_shift(s21_decimal decimal, int shift) {
  s21_decimal res = decimal;
  int direction = shift > 0;
  int abs = direction ? shift : -shift;
  for (int i = 0; i < abs; i++) {
    int last_bit = 0;
    res = s21_decimal_shift_one(res, direction, &last_bit);
  }
  return res;
}

/**
 * @brief Сдвигает число типа s21_int256 на shift позиций
 * shift > 0 - сдвиг вправо
 * shift < 0 - сдвиг влево
 *
 * @param decimal
 * @param shift
 * @return s21_decimal
 */
s21_int256 s21_int256_shift(s21_int256 decimal, int shift) {
  s21_int256 res = decimal;
  int direction = shift > 0;
  shift = direction ? shift : -shift;
  int last_bit = 0;
  while (shift > 0) {
    res = s21_int256_shift_one(res, direction, &last_bit);
    shift--;
  }

  return res;
}