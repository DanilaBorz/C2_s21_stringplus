#include "s21_string.h"

int s21_strncmp(const char *str1, const char *str2, s21_size_t n) {
  // Сравнивает не более первых n байтов str1 и str2
  // str 1 > str2  > 0
  // str1 == str2 = 0
  // str1 < str2  < 0
  int res;
  while (*str1 != '\0' && n && *str1 == *str2) {
    str1++;
    str2++;
    --n;
  }
  if (n == 0) {
    res = 0;
  } else {
    res = *str1 - *str2;
  }
  return res;
}
