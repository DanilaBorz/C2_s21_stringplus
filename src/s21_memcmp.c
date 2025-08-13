#include "s21_string.h"

int s21_memcmp(const void *s1, const void *s2, s21_size_t n) {
  int res = 0;
  const unsigned char *ptr_1 = s1;
  const unsigned char *ptr_2 = s2;
  for (s21_size_t i = 0; i < n; i++) {
    if (ptr_1[i] != ptr_2[i]) {
      res = ptr_1[i] - ptr_2[i];
      i = n;
    }
  }
  return res;
}
