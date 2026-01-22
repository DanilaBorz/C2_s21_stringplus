// Выполняет поиск первого вхождения символа c (беззнаковый тип) в строке, на
// которую указывает аргумент str.
#include "s21_string.h"
char *s21_strchr(const char *str, int c) {
  char *ptr = s21_NULL;
  while (*str != '\0') {
    if (*str == c) {
      break;
    } else {
      str++;
    }
  }
  if (*str == c) {
    ptr = (char *)str;
  }
  return ptr;
}
