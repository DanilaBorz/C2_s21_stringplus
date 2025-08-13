#include "s21_string.h"

void *s21_memcpy(void *dest, const void *src, size_t n) {
  if (dest == NULL || src == NULL || n <= 0) return dest;
  char *d = (char *)dest;
  const char *p = (const char *)src;
  while (n--) *d++ = *p++;
  return dest;
}
