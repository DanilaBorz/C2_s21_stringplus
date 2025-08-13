#include "s21_string.h"

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  s21_size_t min_occurrence = 0;
  int contin = 1;
  while (*str1 != '\0' && contin) {
    const char *temp2 = str2;
    int occur_found = 0;
    while (*temp2 != '\0' && !occur_found) {
      if (*str1 == *temp2) occur_found = 1;
      temp2++;
    }
    if (occur_found) {
      contin = 0;
    } else
      min_occurrence++;
    str1++;
  }
  return min_occurrence;
}
