#include "s21_string.h"

char *s21_strpbrk(const char *str1, const char *str2) {
  if (str1 == NULL || str2 == NULL) return NULL;
  size_t i = 0;
  while (str1[i] != '\0' && !s21_strchr(str2, str1[i])) i++;
  return i == s21_strlen(str1) ? NULL : (char *)(str1 + i);
}
