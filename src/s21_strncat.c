// Добавляет строку, на которую указывает src, в конец строки, на которую
// указывает dest, длиной до n символов.
#include "s21_string.h"
char *s21_strncat(char *dest, const char *src, s21_size_t n) {
  char *ptr = dest;
  s21_size_t k = 0;
  if (dest == s21_NULL) {
    return s21_NULL;
  }

  while (*dest != '\0') {
    dest++;
  }
  while (*src != '\0' && k < n) {
    *dest = *src;
    dest++;
    src++;
    k++;
  }
  *dest = '\0';  // ← ОБЯЗАТЕЛЬНО добавить завершающий ноль

  return ptr;
}
