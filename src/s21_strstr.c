#include "s21_string.h"

char *s21_strstr(const char *haystack, const char *needle) {
  char *res = s21_NULL;
  if (haystack == s21_NULL || needle == s21_NULL) {
    res = s21_NULL;
  }

  if (*needle == '\0') {
    res = (char *)haystack;
  }

  while (*haystack) {
    const char *hays_ptr = haystack;
    const char *need_ptr = needle;

    while (*hays_ptr && *need_ptr && (*hays_ptr == *need_ptr)) {
      hays_ptr++;
      need_ptr++;
    }
    if (*need_ptr == '\0') {
      res = (char *)haystack;
      break;
    }

    haystack++;
  }
  return res;
}
