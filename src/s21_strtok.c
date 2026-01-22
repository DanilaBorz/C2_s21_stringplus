#include "s21_string.h"

char *s21_strtok(char *str, const char *delim) {
  static char *position;
  static char *end;
  char *start;
  if (str != NULL) {
    s21_size_t size_arr = s21_strlen(str);
    end = str + size_arr;
    position = str;
  }
  int flag = 1;
  if (position != end) {
    while (s21_strchr(delim, *position)) {
      position++;
    }
    start = position;
    while (position != end && flag != 0) {
      if (s21_strchr(delim, *position)) {
        *position = '\0';
        flag = 0;
      }
      position++;
    }
  } else {
    start = NULL;
  }
  return start;
}
