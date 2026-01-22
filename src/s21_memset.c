// Копирует символ c (беззнаковый тип) в первые n символов строки, на которую
// указывает аргумент str.
#include "s21_string.h"
void *s21_memset(void *str, int c, s21_size_t n) {
  char *temp = str;
  if (!(s21_strlen(temp) / sizeof(temp[0]) < n)) {
    s21_size_t k = 0;
    while (*temp != '\0' && k != n) {
      *temp = c;
      temp++;
      k++;
    }
  }
  return str;
}
