#ifndef S21_DECIMAL_TYPES_H
#define S21_DECIMAL_TYPES_H

#include <limits.h>
#include <stdint.h>

/*
    The binary representation of a Decimal number consists of a 1-bit sign, a
   96-bit integer number, and a scaling factor that is used to divide the
   integer number and specify what portion of it is a decimal fraction. The
   scaling factor is implicitly the number 10 raised to an exponent between 0
   and 28. The Decimal number can be implemented as a four-element array of
   32-bit signed integers (int bits[4];). bits[0], bits[1], and bits[2] contain
   the low, middle, and high 32 bits of the 96-bit integer, respectively.
    bits[3] contains the scaling factor and sign and consists of the following
   parts:

    Bits 0 through 15, the lower word, are unused and must be zero.
    Bits 16 to 23 must contain an exponent between 0 and 28, indicating the
   power of 10 to divide the integer. Bits 24 through 30 are unused and must be
   zero. Bit 31 contains the sign; 0 is positive and 1 is negative.

    Note that the bit representation distinguishes between negative and positive
   zeros. These values can be treated as equal in all operations.
*/

typedef struct {
  int bits[4];
} s21_decimal;

typedef struct s21_int256 {
  s21_decimal decimals[2];
} s21_int256;

typedef union decimal_bit3 {
  int i;
  struct {
    uint32_t empty2 : 16;
    uint32_t power : 8;
    uint32_t empty1 : 7;
    uint32_t sign : 1;
  } parts;
} decimal_bit3;

typedef union s21_union_decimal {
  s21_decimal decimal;
  s21_int256 int256;
  uint32_t bits[8];
} s21_union_decimal;

typedef struct {
  s21_int256 a;
  s21_int256 b;
  int exp;
  int sign_a;
  int sign_b;
} s21_level_result;  // leveling function return type

#define MAX_BITS 128
#define MAX_BLOCK_BITS 32
#define MAX_WORD_BITS 96

#define SCALE_SHIFT 16
#define SIGN_MASK 0x80000000

#define DECIMAL_MAX_EXP 28
#define DECIMAL_MIN_EXP 0

#define OK 0
#define ERROR 1
#define TOO_BIG 1
#define TOO_SMALL 2
#define DIV_BY_ZERO 3

#endif