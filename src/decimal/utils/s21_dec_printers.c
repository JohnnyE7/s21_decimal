#include "../binary/binary.h"
#include "utils.h"

void s21_print_binary(s21_union_decimal value, int is_struct) {
  char buf[BUF_SIZE] = {0};
  s21_sprint_binary(buf, value, is_struct);
  printf("%s\n", buf);
}
#define s21_print_binary(value, is_struct) \
  s21_print_binary((s21_union_decimal)value, is_struct)

char* s21_sprint_binary(char* dst, s21_union_decimal value, int is_struct) {
  char buf[BUF_SIZE] = {0};
  memset(dst, '\0', strlen(dst));
  int is_value_long =
      !s21_is_decimal_binary_equal_zero(value.int256.decimals[1]);
  for (int i = 0; i < (is_value_long ? 2 : 1); i++) {
    for (int j = 0; j < 3; j++) {
      sprintf(buf, "%#.8x\t", value.int256.decimals[i].bits[j]);
      strcat(dst, buf);
    }
    if (!is_struct || is_value_long) {
      sprintf(buf, "%#.8x", value.int256.decimals[i].bits[3]);
      strcat(dst, buf);
    } else {
      int sign = s21_get_sign(value.int256.decimals[i]);
      int second = s21_get_second_unused_bits(value.int256.decimals[i]);
      int exp = s21_get_exp(value.int256.decimals[i]);
      int first = s21_get_first_unused_bits(value.int256.decimals[i]);

      sprintf(buf, "%x-%.2x-%.2x-%.4x", sign, second, exp, first);
      strcat(dst, buf);
    }
    if (is_value_long && i == 0) strcat(dst, "\n\t\t\t");
  }
  return dst;
}

#define s21_sprint_binary(dst, value, is_struct) \
  s21_sprint_binary(dst, (s21_union_decimal)value, is_struct)

/**
 * @brief Создание строки логов для бинарных операторов
 *
 * @param dst       указатель на строку, в которую будет записана строка лога
 * @param a         левый аргумент типа s21_decimal
 * @param op        оператор
 * @param b         правый аргумент типа s21_decimal
 * @param res       результат оператора типа s21_decimal
 * @param status    Статус выполнения функции
 * @param is_struct флаг, указывающий, необходимость структурировать
 * s21_decimal.bits[3]
 *
 * @return char*    строка лога
 */
char* s21_print_log_binary_op_omni(char* dst, s21_union_decimal a, char* op,
                                   s21_union_decimal b, s21_union_decimal res,
                                   int status, int is_struct) {
  dst[0] = '\0';
  char buf_a[BUF_SIZE] = {0};
  char buf_b[BUF_SIZE] = {0};
  char buf_res[BUF_SIZE] = {0};
  char opstr[BUF_SIZE] = {0};

  a.int256.decimals[1] = s21_decimal_get_0();
  b.int256.decimals[1] = s21_decimal_get_0();
  res.int256.decimals[1] = s21_decimal_get_0();

  s21_sprint_binary(buf_a, a, is_struct);
  s21_sprint_binary(buf_b, b, is_struct);
  s21_sprint_binary(buf_res, res, is_struct);
  sprintf(opstr, "a %s b", op);
  sprintf(dst,
          "\n"
          "\t%-8s:\t%s\n"
          "\t%-8s:\t%s\n"
          "\t%-8s:\t%s\n"
          "\t%-8s:\t%d\n",
          "a", buf_a, "b", buf_b, opstr, buf_res, "status", status);

  return dst;
}

/**
 * @brief Создание строки логов для унарных операторов
 *
 * @param dst       указатель на строку, в которую будет записана строка лога
 * @param a         аргумент типа s21_decimal
 * @param op        оператор
 * @param res       результат оператора типа s21_decimal
 * @param status    Статус выполнения функции
 * @param is_struct флаг, указывающий, необходимость структурировать
 * s21_decimal.bits[3]
 *
 * @return char*    строка лога
 */
char* s21_print_log_unary_op_omni(char* dst, s21_union_decimal a, char* op,
                                  s21_union_decimal res, int status,
                                  int is_struct) {
  char buf_a[100] = {0};
  char buf_res[100] = {0};
  char opstr[100] = {0};

  sprintf(opstr, "%s(a)", op);
  s21_sprint_binary(buf_a, a, is_struct);
  s21_sprint_binary(buf_res, res, is_struct);

  sprintf(dst,
          "\n"
          "\t%-8s:\t%s\n"
          "\t%-8s:\t%s\n"
          "\t%-8s:\t%d\n",
          "a", buf_a, opstr, buf_res, "status", status);
  return dst;
}
