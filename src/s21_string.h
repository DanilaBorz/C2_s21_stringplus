#ifndef S21_STRING_H_
#define S21_STRING_H_

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "s21_errno.h"
#include "s21_error_messages.h"
#include "s21_sprintf.h"
#include "s21_sscanf.h"

#define s21_size_t unsigned long long
#define s21_NULL (void *)0

struct FormatSpec {
  int left_sight;  // выравнивание влево (-)
  int sign;        // Выводит знак плюс всегда(если положительное).
  int space;       // добавления пробела
  int width;       // ширина
  int precision;   // точность
  char length;     // размер данных(h или l)
};

void *s21_memchr(const void *str, int c, size_t n);
int s21_memcmp(const void *str1, const void *str2, s21_size_t n);
void *s21_memcpy(void *dest, const void *src, size_t n);
void *s21_memset(void *str, int c, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strchr(const char *str, int c);
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);
char *s21_strncpy(char *dest, const char *src, s21_size_t n);
unsigned long long s21_strcspn(const char *str1, const char *str2);
char *s21_strerror(int errnum);
unsigned long long s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *str, const char *delim);

int s21_sprintf(char *str, const char *format, ...);
int s21_sscanf(const char *str, const char *format, ...);

// C#
void *s21_to_upper(const char *str);
void *s21_to_lower(const char *str);
void *s21_insert(const char *src, const char *str, size_t start_index);
void *s21_trim(const char *src, const char *trim_chars);

#endif  // S21_STRING_H_
