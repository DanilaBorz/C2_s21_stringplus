#include "s21_errno.h"
#include "s21_error_messages.h"
#include "s21_string.h"

char *s21_strerror(int errnum) {
  // The s21_strerror() function returns a pointer to a string that describes
  // the error code passed in the argument errnum. When errnum is out of range,
  // the function returns EINVAL (Invalid argument) message and sets s21Errno
  // variable (equivalent of errno variable) to EINVAL. Mapping of the error
  // messages is different for MacOS and Linux systems and is defined during
  // compilation.
#ifdef __APPLE__
  static char **errorMessages = errorMessagesMacOS;
#elif defined(__linux__)
  static char **errorMessages = errorMessagesLinux;
#endif
  if (errnum < 1 || errnum > ERROR_COUNT || errorMessages[errnum] == s21_NULL) {
    s21_errno = EINVAL;
    if (errnum) {
      int errnumUnsigned;
      if (errnum < 0) {
#ifdef __APPLE__
        s21_memcpy(errorMessages[0], "Unknown error: -", 16);
#elif defined(__linux__)
        s21_memcpy(errorMessages[0], "Unknown error -", 16);
#endif
        errnumUnsigned = -errnum;
      } else {
#ifdef __APPLE__
        s21_memcpy(errorMessages[0], "Unknown error: ", 15);
#elif defined(__linux__)
        s21_memcpy(errorMessages[0], "Unknown error ", 15);
#endif
        errnumUnsigned = errnum;
      }
      int number = errnumUnsigned, degree = 0;
      while ((number /= 10) > 0) {
        degree++;
      }
      number = errnumUnsigned;
      for (int i = degree; i >= 0; i--) {
        int divisor = 1, exp = degree;
        while (exp > 0) {
          divisor *= 10;
          exp--;
        }
        int ch = (int)((number - number % divisor) / divisor);
        number -= ch * divisor;
        ch += 48;
        degree--;
        size_t messageLength = s21_strlen(errorMessages[0]);
        errorMessages[0][messageLength] = ch;
        errorMessages[0][messageLength + 1] = '\0';
      }
    } else {
#ifdef __APPLE__
      s21_memcpy(errorMessages[0], "Undefined error: 0", 19);
#elif defined(__linux__)
      s21_memcpy(errorMessages[0], "Success", 8);
#endif
    }
    return errorMessages[0];
  }
  return errorMessages[errnum];
}
