#include "s21_string.h"

char *s21_strrchr(const char *str, int c) {
  if (str == NULL) return NULL;
  const char *last_occurrence = NULL;
  while (*str) {
    if (*str == c) last_occurrence = str;
    str++;
  }
  if (*str == c) last_occurrence = str;
  return (char *)last_occurrence;
}
