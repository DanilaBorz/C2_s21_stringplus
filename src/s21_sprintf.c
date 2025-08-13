#include "s21_string.h"

void s21_strcat(char *buffer, const char *str) {
  size_t size = s21_strlen(buffer);
  size_t str_len = s21_strlen(str);
  s21_strncat(buffer + size, str, str_len);
}

void Sign(char *buffer, int flag) {
  char tmp[4096] = {0};
  if (!flag) {
    s21_strcat(tmp, buffer);
    buffer[0] = '+';
    buffer[1] = '\0';
    s21_strcat(buffer, tmp);
  } else {
    s21_strcat(tmp, buffer);
    buffer[0] = '-';
    buffer[1] = '\0';
    s21_strcat(buffer, tmp);
  }
}

void Space(char *buffer) {
  char tmp[4096] = {0};
  s21_strcat(tmp, buffer);
  buffer[0] = ' ';
  buffer[1] = '\0';
  s21_strcat(buffer, tmp);
}

void intToBuffer(char *buffer, void *ptr, int *count, int is_unsigned) {
  unsigned long long int number;
  if (is_unsigned) {
    number = *((unsigned long long int *)ptr);
  } else {
    long long int numberSigned = *((long long int *)ptr);
    number = numberSigned;
  }
  if (number != 0) {
    while (number) {
      buffer[(*count)++] = (number % 10) + '0';
      number = number / 10;
    }
  } else {
    buffer[(*count)++] = '0';
  }
  buffer[*count] = 0;
}

void floatToBuffer(char *buffer, double float_part, int *count, int precision) {
  for (int i = 0; i < precision + 1; i++) {
    float_part *= 10;
    int tmp = (int)float_part;
    buffer[(*count)++] = tmp + '0';
    float_part -= tmp;
  }
}

void bufferRevers(char *buffer) {
  int size = s21_strlen(buffer);
  for (int i = 0; i < size / 2; i++) {
    char tmp = buffer[i];
    buffer[i] = buffer[size - 1 - i];
    buffer[size - 1 - i] = tmp;
  }
}

void fSpecsRounding(char *buffer, int precision, double float_part) {
  int num = s21_strlen(buffer) - 1;
  int tmp = buffer[num] - '0';
  int flag = 0;
  buffer[num] = 0;
  num--;
  if (precision == 0) {
    long double temp = float_part * 10000000000;
    if (temp > 50000000000) {
      flag = 1;
    }
  }
  if (tmp > 4 || flag) {
    flag = 1;
    for (int i = num; i >= 0; i--) {
      if (buffer[i] == '.') {
        i--;
      }
      if (flag) {
        buffer[i] += 1;
        if (buffer[i] > '9') {
          buffer[i] = '0';
        } else {
          flag = 0;
        }
      } else {
        i = -1;
      }
    }
  }
  if (flag) {
    char buffer_tmp[4096] = {0};
    s21_strncat(buffer_tmp, buffer, sizeof(buffer_tmp) - 1);
    buffer[0] = '1';
    buffer[1] = '\0';
    s21_strncat(buffer, buffer_tmp, sizeof(buffer) - 1);
  }
}

void addWidth(char *buffer, struct FormatSpec *format, int *pos) {
  if (format->width > *pos) {
    if (format->left_sight) {
      while (*pos < format->width) {
        buffer[(*pos)++] = ' ';
      }
      buffer[*pos] = '\0';
    } else {
      int k = format->width;
      while (*pos > 0) {
        buffer[--k] = buffer[--(*pos)];
      }
      while (k > 0) {
        buffer[--k] = ' ';
      }
      buffer[format->width] = '\0';
      *pos = format->width;
    }
  }
}

void fSpecsFormatting(char *buffer, double f, struct FormatSpec format) {
  long long int integ_part = (long long int)f;
  double float_part = f - integ_part;
  int count = 0, precision, flag_minus = 0;
  if (f < 0) {
    flag_minus = 1;
    integ_part *= -1;
    float_part *= -1;
  }
  if (format.precision == -1) {
    precision = 6;
  } else {
    precision = format.precision;
  }
  intToBuffer(buffer, &integ_part, &count, 0);
  buffer[count] = '\0';
  bufferRevers(buffer);
  if (!count) {
    buffer[0] = '0';
    buffer[1] = '\0';
    count++;
  }
  if (precision > 0) {
    buffer[count++] = '.';
  }
  floatToBuffer(buffer, float_part, &count, precision);
  buffer[count] = '\0';
  fSpecsRounding(buffer, precision, float_part);
  buffer[count--] = '\0';
  if (flag_minus || format.sign) {
    count++;
    Sign(buffer, flag_minus);
  }
  if ((format.space || ((int)!format.width > count)) && (!format.sign)) {
    Space(buffer);
    count++;
  }
  addWidth(buffer, &format, &count);
}

void addPrecisionInt(char *buffer, struct FormatSpec *format, int *pos) {
  if (format->precision > *pos) {
    while (*pos < format->precision) {
      buffer[(*pos)++] = '0';
    }
  }
  buffer[(*pos)] = '\0';
}

void addSignInt(char *buffer, struct FormatSpec *format, int is_negative,
                int *pos) {
  if (is_negative) {
    buffer[(*pos)++] = '-';
  } else if (format->sign) {
    buffer[(*pos)++] = '+';
  } else if (format->space) {
    buffer[(*pos)++] = ' ';
  }
  buffer[(*pos)] = '\0';
}

void IntSpecsFormatting(char *buffer, struct FormatSpec *format, void *ptr,
                        int is_unsigned) {
  int j = 0, is_negative = 0;
  unsigned long long int argUnsigned;
  if (is_unsigned) {
    argUnsigned = *(unsigned long long int *)ptr;
  } else {
    long long int argSigned = *(long long int *)ptr;
    if (argSigned < 0) {
      argUnsigned = argSigned * (-1);
      is_negative = 1;
    } else {
      argUnsigned = argSigned;
    }
  }
  intToBuffer(buffer, &argUnsigned, &j, 1);
  if (!argUnsigned && !(format->precision)) {
    buffer[--j] = '\0';
  }
  addPrecisionInt(buffer, format, &j);
  if (!is_unsigned) {
    addSignInt(buffer, format, is_negative, &j);
  }
  bufferRevers(buffer);
  addWidth(buffer, format, &j);
}

long long int castArgumentTypeSigned(struct FormatSpec *this_specs,
                                     va_list *args) {
  long long int arg = 0;
  if (this_specs->length == 0) {
    int toInt = va_arg(*args, int);
    arg = toInt;
  } else if (this_specs->length == 'h') {
    short int toShortInt = va_arg(*args, int);
    arg = toShortInt;
  } else if (this_specs->length == 'l') {
    long int toLongInt = va_arg(*args, long int);
    arg = toLongInt;
  }
  return arg;
}

unsigned long long int castArgumentTypeUnsigned(struct FormatSpec *this_specs,
                                                va_list *args) {
  unsigned long long int arg = 0;
  if (this_specs->length == 0) {
    unsigned int toUnsignedInt = va_arg(*args, unsigned int);
    arg = toUnsignedInt;
  } else if (this_specs->length == 'h') {
    unsigned int toUnsignedShortInt = va_arg(*args, unsigned int);
    arg = (unsigned short)toUnsignedShortInt;
  } else if (this_specs->length == 'l') {
    unsigned long int toUnsignedLongInt = va_arg(*args, unsigned long int);
    arg = toUnsignedLongInt;
  }
  return arg;
}

void structReset(struct FormatSpec *this_specs) {
  this_specs->left_sight = 0;
  this_specs->sign = 0;
  this_specs->space = 0;
  this_specs->precision = -1;
  this_specs->width = 0;
  this_specs->length = 0;
}

void checkFlags(char **sym, struct FormatSpec *this_specs) {
  while (**sym == ' ' || **sym == '-' || **sym == '+') {
    if (**sym == ' ') {
      this_specs->space = 1;
    } else if (**sym == '-') {
      this_specs->left_sight = 1;
    } else if (**sym == '+') {
      this_specs->sign = 1;
    }
    (*sym)++;
  }
}

void checkWidth(char **sym, struct FormatSpec *this_specs) {
  while (**sym >= '0' && **sym <= '9') {
    this_specs->width = this_specs->width * 10 + (**sym - '0');
    (*sym)++;
  }
}

void checkPrecision(char **sym, struct FormatSpec *this_specs) {
  if (**sym == '.') {
    this_specs->precision = 0;
    (*sym)++;
    while (**sym >= '0' && **sym <= '9') {
      this_specs->precision = this_specs->precision * 10 + (**sym - '0');
      (*sym)++;
    }
  }
}

void checkLength(char **sym, struct FormatSpec *this_specs) {
  if (**sym == 'h') {
    this_specs->length = 'h';
    (*sym)++;
  } else if (**sym == 'l') {
    this_specs->length = 'l';
    (*sym)++;
  }
}

void s_flag(char *buffer, const char *str, struct FormatSpec *spec) {
  if (!str) str = "(null)";
  size_t str_len = s21_strlen(str);
  if (spec->precision >= 0 && (size_t)spec->precision < str_len) {
    str_len = (size_t)spec->precision;
  }
  size_t padding = 0;
  if ((size_t)spec->width > str_len) {
    padding = (size_t)(spec->width) - str_len;
  }
  if (spec->left_sight) {
    s21_strncpy(buffer, str, str_len);
    for (size_t i = 0; i < padding; i++) {
      buffer[str_len + i] = ' ';
    }
    buffer[str_len + padding] = '\0';
  } else {
    for (size_t i = 0; i < padding; i++) {
      buffer[i] = ' ';
    }
    // Потом копируем строку
    s21_strncpy(buffer + padding, str, str_len);
    buffer[padding + str_len] = '\0';
  }
}

void cSpecFormatting(char *minibuffer, char letter, int w, int minus) {
  int count = 0;
  int right_side = minus;
  for (int i = 0; i < (w - 1) && !right_side; i++) {
    minibuffer[count++] = ' ';
  }
  minibuffer[count++] = letter;
  for (int i = 0; i < (w - 1) && right_side; i++) {
    minibuffer[count++] = ' ';
  }
  minibuffer[count] = '\0';
}

void logicSpecs(char *str, int *str_idx, char **sym,
                struct FormatSpec *this_specs, va_list *args, int *flag_zero) {
  char buffer[4096];
  int str_size = 0;
  buffer[0] = 0;
  if (**sym == 'c') {
    int c = va_arg(*args, int);
    if (c == '\0') *flag_zero = 1;
    cSpecFormatting(buffer, (char)c, this_specs->width, this_specs->left_sight);
    str_size = (c == '\0') ? 1 : (int)s21_strlen(buffer);
  } else if (**sym == 'd') {
    long long int d = castArgumentTypeSigned(this_specs, args);
    IntSpecsFormatting(buffer, this_specs, &d, 0);
    str_size = (int)s21_strlen(buffer);
  } else if (**sym == 'f') {
    double f = va_arg(*args, double);
    fSpecsFormatting(buffer, f, *this_specs);
    str_size = (int)s21_strlen(buffer);
  } else if (**sym == 's') {
    char *s = va_arg(*args, char *);
    if (s == NULL || (uintptr_t)s < 0x1000) {
      s = "(null)";
    }
    s_flag(buffer, s, this_specs);
    str_size = (int)s21_strlen(buffer);

  } else if (**sym == 'u') {
    unsigned long long int u = castArgumentTypeUnsigned(this_specs, args);
    IntSpecsFormatting(buffer, this_specs, &u, 1);
    str_size = (int)s21_strlen(buffer);
  } else if (**sym == '%') {
    s21_strncat(buffer, "%%", 1);
    str_size = (int)s21_strlen(buffer);
  } else {
    buffer[0] = **sym;
    buffer[1] = '\0';
    str_size = 1;
  }
  s21_strcat(str, buffer);
  *str_idx += str_size;
  (*sym)++;
}

int s21_sprintf(char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);
  int str_index = 0;
  char *sym = (char *)format;
  struct FormatSpec this_specs;
  str[0] = 0;
  int flag_zero = 0;
  while (*sym != '\0' && !flag_zero) {
    structReset(&this_specs);
    if (*sym == '%') {
      sym++;
      checkFlags(&sym, &this_specs);
      checkWidth(&sym, &this_specs);
      checkPrecision(&sym, &this_specs);
      checkLength(&sym, &this_specs);
      logicSpecs(str, &str_index, &sym, &this_specs, &args, &flag_zero);
    } else {
      str[str_index++] = *sym;
      str[str_index] = 0;
      sym++;
    }
  }
  str[str_index] = '\0';
  va_end(args);
  return str_index;
}
