#include "s21_string.h"

unsigned long long s21_strlen(const char *str) {
  if (!str) return 0;
  int i = 0;
  while (str[i] != '\0') {
    i++;
  }
  return (unsigned long long)(i);
}
