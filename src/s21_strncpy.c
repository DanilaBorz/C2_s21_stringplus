#include "s21_string.h"

char *s21_strncpy(char *dest, const char *src, s21_size_t n) {
  // Копирует до n символов из строки, на которую указывает src, в dest.
  // возвращает dest
  // если src меньше n символов. то прибавляет '\0'
  char *res = dest;
  s21_size_t i;
  if (dest != s21_NULL) {
    for (i = 0; i < n && *src != '\0'; i++) {
      *dest++ = *src++;
    }
    if (i < n)  // src - не весь src исчерпался
      *dest = '\0';
  }
  return res;
}
