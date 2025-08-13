#ifndef S21_ERROR_MESSAGES
#define S21_ERROR_MESSAGES

extern int s21_errno;

#ifdef __APPLE__
extern char *errorMessagesMacOS[];
#define ERROR_COUNT 106
#elif defined(__linux__)
extern char *errorMessagesLinux[];
#define ERROR_COUNT 133
#endif

#endif
