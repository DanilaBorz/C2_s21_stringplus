#-----COLOURS------------
GREEN = \033[32m
RED = \033[31m
RESET = \033[0m

#-----VARIABLES----------
S21_STRING = s21_string.a
TEST = tests.c
CC = gcc
SRCS = $(wildcard s21_*.c)
OBJS = $(SRCS:.c=.o)
CFLAGS = -Wall -Werror -Wextra -std=c11 -c -g
GCOVFLAGS = --coverage

OS := $(shell uname -s)
ifeq ($(OS), Linux)
    LDFLAGS = -lcheck -lm -lsubunit
else
    LDFLAGS = -lcheck -lm
endif

#-----TARGETS------------
.PHONY: all clean test gcov_report asan

all: $(S21_STRING)
	@echo "$(GREEN)Library $(S21_STRING) built.$(RESET)"
	@rm -f *.o  # Чистка .o после сборки

$(S21_STRING): $(OBJS)
	ar rc $@ $^
	ranlib $@

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

test: $(S21_STRING) $(TEST)
	$(CC) $(TEST) $(S21_STRING) $(LDFLAGS) -g -o test.out
	./test.out
	@rm -f test.out *.o

gcov_report: $(SRCS) $(TEST)
	$(CC) $(GCOVFLAGS) $(SRCS) $(TEST) $(LDFLAGS) -o test.out
	./test.out
	lcov -t "report" -c -d . -o gcov_report.info
	genhtml -o report gcov_report.info
	@rm -f test.out *.o *.gcno *.gcda
	@echo "$(GREEN)Report generated: open ./report/index.html$(RESET)"

asan: CFLAGS += -g -O1 -fsanitize=address -fno-omit-frame-pointer
asan: clean $(S21_STRING)
	$(CC) -g -O1 -fsanitize=address -fno-omit-frame-pointer $(TEST) $(S21_STRING) $(LDFLAGS) -o asan.out
	./asan.out

clean:
	@rm -f $(S21_STRING) *.o *.gcno *.gcda *.gcov *.info test.out asan.out
	@rm -rf report
	@echo "$(RED)All cleaned.$(RESET)"
