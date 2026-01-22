#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_string.h"

void memcharTests(TCase *tc_core);
void memcmpTests(TCase *tc_core);
void memcpyTests(TCase *tc_core);
void strncmpTests(TCase *tc_core);
void strncpyTests(TCase *tc_core);
void strcspnTests(TCase *tc_core);
void strrchrTests(TCase *tc_core);
void strstrTests(TCase *tc_core);
void strtokTests(TCase *tc_core);
void trimTests(TCase *tc_core);
void memsetTests(TCase *tc_core);
void strncatTests(TCase *tc_core);
void strrchrTests(TCase *tc_core);
void to_upperTests(TCase *tc_core);
void to_lowerTests(TCase *tc_core);
void insertTests(TCase *tc_core);
void strerrorTests(TCase *tc_core);
void strlenTests(TCase *tc_core);
void strpbrkTests(TCase *tc_core);
void stprintfTests(TCase *tc_core);

int main(void) {
  Suite *s;
  TCase *tc_core;
  s = suite_create("S21_String");
  tc_core = tcase_create("S21_String");
  memcharTests(tc_core);
  memcmpTests(tc_core);
  memcpyTests(tc_core);
  strncmpTests(tc_core);
  strncpyTests(tc_core);
  strcspnTests(tc_core);
  strrchrTests(tc_core);
  strstrTests(tc_core);
  strtokTests(tc_core);
  trimTests(tc_core);
  memsetTests(tc_core);
  strncatTests(tc_core);
  strrchrTests(tc_core);
  to_upperTests(tc_core);
  to_lowerTests(tc_core);
  insertTests(tc_core);
  strerrorTests(tc_core);
  strlenTests(tc_core);
  strpbrkTests(tc_core);
  stprintfTests(tc_core);
  suite_add_tcase(s, tc_core);
  SRunner *sr;
  sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  srunner_free(sr);
  return 0;
}

// <------ memchr
START_TEST(test_memchr_1) {
  char src[] = "Bóbr Kurwa!";
  char *p = memchr(src, 'K', strlen(src) + 5);
  char *s21_p = s21_memchr(src, 'K', s21_strlen(src) + 5);
  ck_assert_mem_eq(p, s21_p, s21_strlen(src) + 5);
}
END_TEST
START_TEST(test_memchr_2) {
  char src[] = "Bóbr Kurwa!";
  char *p = memchr(src, ' ', strlen(src));
  char *s21_p = s21_memchr(src, ' ', s21_strlen(src));
  ck_assert_mem_eq(p, s21_p, s21_strlen(src));
}
END_TEST
START_TEST(test_memchr_3) {
  char src[] = "Bóbr Kurwa!";
  char *p = memchr(src, '!', strlen(src));
  char *s21_p = s21_memchr(src, '!', s21_strlen(src));
  ck_assert_mem_eq(p, s21_p, s21_strlen(src));
}
END_TEST
START_TEST(test_memchr_4) {
  char src[] = ":,.;:;()";
  char *p = memchr(src, ';', strlen(src));
  char *s21_p = s21_memchr(src, ';', s21_strlen(src));
  ck_assert_mem_eq(p, s21_p, s21_strlen(src));
}
END_TEST
START_TEST(test_memchr_5) {
  char src[] = ":,.;:;()";
  char *p = memchr(src, '.', strlen(src));
  char *s21_p = s21_memchr(src, '.', s21_strlen(src));
  ck_assert_mem_eq(p, s21_p, s21_strlen(src));
}
END_TEST
START_TEST(test_memchr_6) {
  char src[] = ":,.;:;()";
  char *p = memchr(src, '(', strlen(src));
  char *s21_p = s21_memchr(src, '(', s21_strlen(src));
  ck_assert_mem_eq(p, s21_p, s21_strlen(src));
}
END_TEST

// <------ memcmp
START_TEST(test_memcmp_1) {
  char src1[] = "Bóbr Kurwa!";
  char src2[] = "Bóbr Kurwa, ja pierdolę";
  int res = memcmp(src1, src2, 5);
  int s21_res = s21_memcmp(src1, src2, 5);
  ck_assert_int_eq(res, s21_res);
}
END_TEST

START_TEST(test_memcmp_2) {
  char src1[] = "Bóbr Kurwa!";
  char src2[] = "Bóbr Kurwa, ja pierdolę";
  int res = memcmp(src1, src2, strlen(src2));
  int s21_res = s21_memcmp(src1, src2, s21_strlen(src2));
  ck_assert_int_eq(res, s21_res);
}
END_TEST
START_TEST(test_memcmp_3) {
  char src1[] =
      "1234авпа232"
      ""
      "\"";
  char src2[] =
      "1234авпа232"
      ""
      "\"";
  int res = memcmp(src1, src2, strlen(src2));
  int s21_res = s21_memcmp(src1, src2, s21_strlen(src2));
  ck_assert_int_eq(res, s21_res);
}
END_TEST
START_TEST(test_memcmp_4) {
  char src1[] = "Полюшко-поле,Полюшко, широко поле,Едут по полю герои,";
  char src2[] = "Едут по полю герои Эх, да Русской Армии герои!";
  int res = memcmp(src1, src2, strlen(src1));
  int s21_res = s21_memcmp(src1, src2, s21_strlen(src1));
  ck_assert_int_eq(res, s21_res);
}
END_TEST
START_TEST(test_memcmp_5) {
  char src1[] = "\\ ** \n";
  char src2[] = "\\ ** \n";
  int res = memcmp(src1, src2, strlen(src1));
  int s21_res = s21_memcmp(src1, src2, s21_strlen(src1));
  ck_assert_int_eq(res, s21_res);
}
END_TEST
START_TEST(test_memcmp_6) {
  char src1[] = "абракадабра";
  char src2[] = "симаслабаим";
  int res = memcmp(src1, src2, 5);
  int s21_res = s21_memcmp(src1, src2, 5);
  ck_assert_int_eq(res, s21_res);
}
END_TEST

// <------ memcpy
START_TEST(test_memcpy_1) {
  char src[] = "Hello bobr!";

  char s21_arr[5];
  char arr[5];
  s21_memcpy(s21_arr, src, 3);
  memcpy(arr, src, 3);
  ck_assert_mem_eq(s21_arr, arr, 3);
}
END_TEST
START_TEST(test_memcpy_2) {
  char src[] = "bóbr kurwa, ja pierdolę";
  int size = s21_strlen(src);
  char s21_arr[size];
  char arr[size];
  s21_memcpy(s21_arr, src, size + 1);
  memcpy(arr, src, size + 1);
  ck_assert_mem_eq(s21_arr, arr, size + 1);
}
END_TEST
START_TEST(test_memcpy_3) {
  char src[] = "bóbr kurwa, ja pierdolę";
  int size = s21_strlen(src);
  char s21_arr[size];
  char arr[size];
  s21_memcpy(s21_arr, src, size + 1);
  memcpy(arr, src, size + 1);
  ck_assert_mem_eq(s21_arr, arr, size + 1);
}
END_TEST
START_TEST(test_memcpy_4) {
  char src[] = ":,.;:;()";
  int size = s21_strlen(src);
  char s21_arr[size];
  char arr[size];
  s21_memcpy(s21_arr, src, size + 1);
  memcpy(arr, src, size + 1);
  ck_assert_mem_eq(s21_arr, arr, size + 1);
}
END_TEST
START_TEST(test_memcpy_5) {
  char src[] = "gfdgdffdfgfd!!";
  char s21_arr[5];
  char arr[5];
  s21_memcpy(s21_arr, src, 3);
  memcpy(arr, src, 3);
  ck_assert_mem_eq(s21_arr, arr, 3);
}
END_TEST
START_TEST(test_memcpy_6) {
  char src[] = "hello";
  int size = s21_strlen(src);
  char s21_arr[size];
  char arr[size];
  s21_memcpy(s21_arr, src, size + 1);
  memcpy(arr, src, size + 1);
  ck_assert_mem_eq(s21_arr, arr, size + 1);
}
END_TEST
// <------ strrchr
END_TEST
START_TEST(test_strrchr_1) {
  char str1[] = "banana";
  int a = 'a';
  ck_assert_str_eq(s21_strrchr(str1, a), strrchr(str1, a));
}
END_TEST
START_TEST(test_strrchr_2) {
  char str1[] = "adsdr";
  int a = 'd';
  ck_assert_str_eq(s21_strrchr(str1, a), strrchr(str1, a));
}
END_TEST
START_TEST(test_strrchr_3) {
  char str1[] = "sdfsdflkjsdfs";
  int a = 'f';
  ck_assert_str_eq(s21_strrchr(str1, a), strrchr(str1, a));
}
END_TEST
START_TEST(test_strrchr_4) {
  char str1[] = "fdgdqfg";
  int a = 'q';
  ck_assert_str_eq(s21_strrchr(str1, a), strrchr(str1, a));
}
END_TEST
START_TEST(test_strrchr_5) {
  char str1[] = "weqds!adasd";
  int a = '!';
  ck_assert_str_eq(s21_strrchr(str1, a), strrchr(str1, a));
}
END_TEST
START_TEST(test_strrchr_6) {
  char str1[] = "qweqweqweqw";
  int a = 'e';
  ck_assert_str_eq(s21_strrchr(str1, a), strrchr(str1, a));
}
END_TEST
// <------ strstr
START_TEST(test_strstr_1) {
  char str1[] = "qweqweqweqw";
  char str2[] = "qw";
  ck_assert_str_eq(s21_strstr(str1, str2), strstr(str1, str2));
}
END_TEST
START_TEST(test_strstr_2) {
  char str1[] = "abcd";
  char str2[] = "ab";
  ck_assert_str_eq(s21_strstr(str1, str2), strstr(str1, str2));
}
END_TEST
START_TEST(test_strstr_3) {
  char str1[] = "HELLO";
  char str2[] = "HE";
  ck_assert_str_eq(s21_strstr(str1, str2), strstr(str1, str2));
}
END_TEST
START_TEST(test_strstr_4) {
  char str1[] = "HelloWorld";
  char str2[] = "World";
  ck_assert_str_eq(s21_strstr(str1, str2), strstr(str1, str2));
}
END_TEST
START_TEST(test_strstr_5) {
  char str1[] = "PUNXNOTDEAD";
  char str2[] = "NOTD";
  ck_assert_str_eq(s21_strstr(str1, str2), strstr(str1, str2));
}
END_TEST
START_TEST(test_strstr_6) {
  char str1[] = "I LOVE C LANGUAGE";
  char str2[] = "C LANG";
  ck_assert_str_eq(s21_strstr(str1, str2), strstr(str1, str2));
}
END_TEST
// <------ strncmp
START_TEST(test_strncmp_1) {
  char str1[] = "I like programming";
  char str2[] = "programming";
  ck_assert_int_eq(s21_strncmp(str1, str2, 3), strncmp(str1, str2, 3));
}
END_TEST
START_TEST(test_strncmp_2) {
  char str1[] = "";
  char str2[] = "programming";
  ck_assert_int_eq(s21_strncmp(str1, str2, 3), strncmp(str1, str2, 3));
}
END_TEST
START_TEST(test_strncmp_3) {
  char str1[] = "I like programming";
  char str2[] = "";
  ck_assert_int_eq(s21_strncmp(str1, str2, 3), strncmp(str1, str2, 3));
}
END_TEST
START_TEST(test_strncmp_4) {
  char str1[] = "I love it";
  char str2[] = "programming";
  ck_assert_int_eq(s21_strncmp(str1, str2, 3), strncmp(str1, str2, 3));
}
END_TEST
START_TEST(test_strncmp_5) {
  char str1[] = "_93vhji&nfj*";
  char str2[] = "_93vhkdhdfg";
  ck_assert_int_eq(s21_strncmp(str1, str2, 3), strncmp(str1, str2, 3));
}
END_TEST
START_TEST(test_strncmp_6) {
  char str1[] = "oo1ooo0gnvidgb";
  char str2[] = "oo2ooo0gnvidgb";
  ck_assert_int_eq(s21_strncmp(str1, str2, 3), strncmp(str1, str2, 3));
}
END_TEST
// <------ strncpy
START_TEST(test_strncpy_1) {
  char str1[] = "I like programming";
  char str2[] = "programming";
  ck_assert_str_eq(s21_strncpy(str1, str2, 0), strncpy(str1, str2, 0));
}
END_TEST
START_TEST(test_strncpy_2) {
  char str1[] = "fjsgfdgdfhggh";
  char str2[] = "programming";
  ck_assert_str_eq(s21_strncpy(str1, str2, 3), strncpy(str1, str2, 3));
}
END_TEST
START_TEST(test_strncpy_3) {
  char str1[] = "I like programming";
  char str2[] = "";
  ck_assert_str_eq(s21_strncpy(str1, str2, 3), strncpy(str1, str2, 3));
}
END_TEST
START_TEST(test_strncpy_4) {
  char str1[] = "I love it";
  char str2[] = "programming";
  ck_assert_str_eq(s21_strncpy(str1, str2, 2), strncpy(str1, str2, 2));
}
END_TEST
START_TEST(test_strncpy_5) {
  char str1[] = "_93vhji&nfj*";
  char str2[] = "";
  ck_assert_str_eq(s21_strncpy(str1, str2, 1), strncpy(str1, str2, 1));
}
END_TEST
START_TEST(test_strncpy_6) {
  char str1[] = "oo1ooo0gnvidgb";
  char str2[] = "__________";
  ck_assert_str_eq(s21_strncpy(str1, str2, 10), strncpy(str1, str2, 10));
}
END_TEST
// <------ strcspn
START_TEST(test_strcspn_1) {
  char str1[] = "I like programming";
  char str2[] = "programming";
  ck_assert_int_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST
START_TEST(test_strcspn_2) {
  char str1[] = "";
  char str2[] = "programming";
  ck_assert_int_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST
START_TEST(test_strcspn_3) {
  char str1[] = "I like programming";
  char str2[] = "";
  ck_assert_int_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST
START_TEST(test_strcspn_4) {
  char str1[] = "I love it";
  char str2[] = "programming";
  ck_assert_int_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST
START_TEST(test_strcspn_5) {
  char str1[] = "_93vhji&nfj*";
  char str2[] = "";
  ck_assert_int_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST
START_TEST(test_strcspn_6) {
  char str1[] = "oo1ooo0gnvidgb";
  char str2[] = "__________";
  ck_assert_int_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST
// <------ strtok
START_TEST(test_strtok_1) {
  char str[] = "so call me, maybe?";
  char delim[] = " ,";
  ck_assert_str_eq(s21_strtok(str, delim), strtok(str, delim));
}
END_TEST
START_TEST(test_strtok_2) {
  char str[] = "*90\n864";
  char delim[] = "\n";
  ck_assert_str_eq(s21_strtok(str, delim), strtok(str, delim));
}
END_TEST
START_TEST(test_strtok_3) {
  char str[] = "BFG9000";
  char delim[] = "0";
  ck_assert_str_eq(s21_strtok(str, delim), strtok(str, delim));
}
END_TEST
START_TEST(test_strtok_4) {
  char str[] = "В лесу родилась ёлочка, В лесу она росла.";
  char delim[] = ", .В";
  ck_assert_str_eq(s21_strtok(str, delim), strtok(str, delim));
}
END_TEST
START_TEST(test_strtok_5) {
  char str[] = "McLaren Formula 1 Champion!";
  char delim[] = "Ll 1F";
  ck_assert_str_eq(s21_strtok(str, delim), strtok(str, delim));
}
END_TEST
START_TEST(test_strtok_6) {
  char str[] = "\n\0\\";
  char delim[] = "\0";
  ck_assert_str_eq(s21_strtok(str, delim), strtok(str, delim));
}
END_TEST
// <------ trim
START_TEST(test_trim_1) {
  char str1[] = "!*!*&HELLO*!";
  char str2[] = "!*&";
  char *str3 = s21_trim(str1, str2);
  ck_assert_str_eq(str3, "HELLO");
  free(str3);
}
END_TEST
START_TEST(test_trim_2) {
  char str1[] = "WORLD*!";
  char str2[] = "!*";
  char *str3 = s21_trim(str1, str2);
  ck_assert_str_eq(str3, "WORLD");
  free(str3);
}
END_TEST
START_TEST(test_trim_3) {
  char str1[] = "#PUNX?";
  char str2[] = "#?";
  char *str3 = s21_trim(str1, str2);
  ck_assert_str_eq(str3, "PUNX");
  free(str3);
}
END_TEST
START_TEST(test_trim_4) {
  char str1[] = "*$$N*OT!";
  char str2[] = "!*$";
  char *str3 = s21_trim(str1, str2);
  ck_assert_str_eq(str3, "N*OT");
  free(str3);
}
END_TEST
START_TEST(test_trim_5) {
  char str1[] = "DEAD";
  char str2[] = "!*&";
  char *str3 = s21_trim(str1, str2);
  ck_assert_str_eq(str3, "DEAD");
  free(str3);
}
END_TEST
START_TEST(test_trim_6) {
  char str1[] = "^&!YOULKE!T?";
  char str2[] = "!^&";
  char *str3 = s21_trim(str1, str2);
  ck_assert_str_eq(str3, "YOULKE!T?");
  free(str3);
}
END_TEST
// <------ memset
START_TEST(test_memset_1) {
  char str[] = "SA";
  ck_assert_str_eq(s21_memset(str, '*', 3), memset(str, '*', 3));
}
END_TEST
START_TEST(test_memset_2) {
  char str[] = "Savushka";
  ck_assert_str_eq(s21_memset(str, 'o', 4), memset(str, 'o', 4));
}
END_TEST
START_TEST(test_memset_3) {
  char str[] = "I'm so tired!";
  ck_assert_str_eq(s21_memset(str, '#', 5), memset(str, '#', 5));
}
END_TEST
START_TEST(test_memset_4) {
  char str[] = "Bbcdef";
  ck_assert_str_eq(s21_memset(str, 'A', 1), memset(str, 'A', 1));
}
END_TEST
START_TEST(test_memset_5) {
  char str[] = "DS_bootcamp";
  ck_assert_str_eq(s21_memset(str, '?', 7), memset(str, '?', 7));
}
END_TEST
START_TEST(test_memset_6) {
  char str[] = " * * :< ^-^";
  ck_assert_str_eq(s21_memset(str, 'x', 4), memset(str, 'x', 4));
}
END_TEST
// <------ strncat
START_TEST(test_strncat_1) {
  char dest[20] = "Saaaa";
  char src[] = "vushka!!!";
  ck_assert_str_eq(s21_strncat(dest, src, 3), strncat(dest, src, 3));
}
END_TEST
START_TEST(test_strncat_2) {
  char dest[20] = "Sa";
  char src[] = "vushka";
  ck_assert_str_eq(s21_strncat(dest, src, 2), strncat(dest, src, 2));
}
END_TEST
START_TEST(test_strncat_3) {
  char dest[20] = "I'm ";
  char src[] = "so tired!";
  ck_assert_str_eq(s21_strncat(dest, src, 4), strncat(dest, src, 4));
}
END_TEST
START_TEST(test_strncat_4) {
  char dest[20] = " *";
  char src[] = "-* ";
  ck_assert_str_eq(s21_strncat(dest, src, 2), strncat(dest, src, 2));
}
END_TEST
START_TEST(test_strncat_5) {
  char dest[20] = "^_^ ";
  char src[] = ":<";
  ck_assert_str_eq(s21_strncat(dest, src, 2), strncat(dest, src, 2));
}
END_TEST
START_TEST(test_strncat_6) {
  char dest[20] = "Abcd";
  char src[] = "efgh";
  ck_assert_str_eq(s21_strncat(dest, src, 3), strncat(dest, src, 3));
}
END_TEST
// <------ strchr
START_TEST(test_strchr_1) {
  char dest[] = "Abcd";
  ck_assert_str_eq(s21_strchr(dest, 'c'), strchr(dest, 'c'));
}
END_TEST
START_TEST(test_strchr_2) {
  char dest[] = "Abcdefghi";
  ck_assert_str_eq(s21_strchr(dest, 'i'), strchr(dest, 'i'));
}
END_TEST
START_TEST(test_strchr_3) {
  char dest[] = "Abcd";
  ck_assert_str_eq(s21_strchr(dest, 'i'), strchr(dest, 'i'));
}
END_TEST
START_TEST(test_strchr_4) {
  char dest[] = "Savushka";
  ck_assert_str_eq(s21_strchr(dest, 'a'), strchr(dest, 'a'));
}
END_TEST
START_TEST(test_strchr_5) {
  char dest[] = "*_* :<";
  ck_assert_str_eq(s21_strchr(dest, ':'), strchr(dest, ':'));
}
END_TEST
START_TEST(test_strchr_6) {
  char dest[] = "";
  ck_assert_str_eq(s21_strchr(dest, 'c'), strchr(dest, 'c'));
}
END_TEST
// <------ to_upper
START_TEST(test_to_upper_1) {
  char dest[] = "SaVuShKa!";
  char *result = s21_to_upper(dest);
  ck_assert_str_eq(result, "SAVUSHKA!");
  free(result);
}
END_TEST
START_TEST(test_to_upper_2) {
  char dest[] = "piu-piu-piu";
  char *result = s21_to_upper(dest);
  ck_assert_str_eq(result, "PIU-PIU-PIU");
  free(result);
}
END_TEST
START_TEST(test_to_upper_3) {
  char dest[] = ":< ^-^ >:";
  char *result = s21_to_upper(dest);
  ck_assert_str_eq(result, ":< ^-^ >:");
  free(result);
}
END_TEST
START_TEST(test_to_upper_4) {
  char dest[] = "*_* *_*";
  char *result = s21_to_upper(dest);
  ck_assert_str_eq(result, "*_* *_*");
  free(result);
}
END_TEST
START_TEST(test_to_upper_5) {
  char dest[] = "abcdef";
  char *result = s21_to_upper(dest);
  ck_assert_str_eq(result, "ABCDEF");
  free(result);
}
END_TEST
START_TEST(test_to_upper_6) {
  char dest[] = "anechka";
  char *result = s21_to_upper(dest);
  ck_assert_str_eq(result, "ANECHKA");
  free(result);
}
END_TEST
// <------ to_lower
START_TEST(test_to_lower_1) {
  char dest[] = "SaVuShKa!";
  char *result = s21_to_lower(dest);
  ck_assert_str_eq(result, "savushka!");
  free(result);
}
END_TEST
START_TEST(test_to_lower_2) {
  char dest[] = "piu-piu-piu";
  char *result = s21_to_lower(dest);
  ck_assert_str_eq(result, "piu-piu-piu");
  free(result);
}
END_TEST
START_TEST(test_to_lower_3) {
  char dest[] = ":< ^-^ >:";
  char *result = s21_to_lower(dest);
  ck_assert_str_eq(result, ":< ^-^ >:");
  free(result);
}
END_TEST
START_TEST(test_to_lower_4) {
  char dest[] = "*_* *_*";
  char *result = s21_to_lower(dest);
  ck_assert_str_eq(result, "*_* *_*");
  free(result);
}
END_TEST
START_TEST(test_to_lower_5) {
  char dest[] = "ABCDEF";
  char *result = s21_to_lower(dest);
  ck_assert_str_eq(result, "abcdef");
  free(result);
}
END_TEST
START_TEST(test_to_lower_6) {
  char dest[] = "aNeChKa";
  char *result = s21_to_lower(dest);
  ck_assert_str_eq(result, "anechka");
  free(result);
}
END_TEST
// <------ insert
START_TEST(test_insert_1) {
  char dest[] = "Savka";
  char src[] = "ush";
  char *result = s21_insert(dest, src, 3);
  ck_assert_str_eq(result, "Savushka");
  free(result);
}
END_TEST
START_TEST(test_insert_2) {
  char dest[] = "Abcdef";
  char src[] = "123";
  char *result = s21_insert(dest, src, 1);
  ck_assert_str_eq(result, "A123bcdef");
  free(result);
}
END_TEST
START_TEST(test_insert_3) {
  char dest[] = "Abcd";
  char src[] = "ef";
  char *result = s21_insert(dest, src, 3);
  ck_assert_str_eq(result, "Abcefd");
  free(result);
}
END_TEST
START_TEST(test_insert_4) {
  char dest[] = "I know";
  char src[] = "don't ";
  char *result = s21_insert(dest, src, 2);
  ck_assert_str_eq(result, "I don't know");
  free(result);
}
END_TEST
START_TEST(test_insert_5) {
  char dest[] = "Some tests";
  char src[] = "normal ";
  char *result = s21_insert(dest, src, 5);
  ck_assert_str_eq(result, "Some normal tests");
  free(result);
}
END_TEST
START_TEST(test_insert_6) {
  char dest[] = "123=36";
  char src[] = "*";
  char *result = s21_insert(dest, src, 2);
  ck_assert_str_eq(result, "12*3=36");
  free(result);
}
END_TEST
// <------ strerror
START_TEST(test_strerror_1) {
  for (int errnum = 1; errnum <= ERROR_COUNT; errnum++) {
    ck_assert_str_eq(s21_strerror(errnum), strerror(errnum));
  }
}
END_TEST
START_TEST(test_strerror_2) {
  int errnum = 1000;
  ck_assert_str_eq(s21_strerror(errnum), strerror(errnum));
}
END_TEST
START_TEST(test_strerror_3) {
  int errnum = 23456;
  ck_assert_str_eq(s21_strerror(errnum), strerror(errnum));
}
END_TEST
START_TEST(test_strerror_4) {
  int errnum = -1;
  ck_assert_str_eq(s21_strerror(errnum), strerror(errnum));
}
END_TEST
START_TEST(test_strerror_5) {
  int errnum = -10500;
  ck_assert_str_eq(s21_strerror(errnum), strerror(errnum));
}
END_TEST
START_TEST(test_strerror_6) {
  int errnum = 0;
  ck_assert_str_eq(s21_strerror(errnum), strerror(errnum));
}
END_TEST
// <------ strlen
START_TEST(test_strlen_1) {
  char *str1 = "This is a test string";
  ck_assert_int_eq(s21_strlen(str1), strlen(str1));
}
END_TEST
START_TEST(test_strlen_2) {
  char *str1 = "1234.4563E+10";
  ck_assert_int_eq(s21_strlen(str1), strlen(str1));
}
END_TEST
START_TEST(test_strlen_3) {
  char *str1 = "";
  ck_assert_int_eq(s21_strlen(str1), strlen(str1));
}
END_TEST
START_TEST(test_strlen_4) {
  char *str1 = "This is anot\0her test string";
  ck_assert_int_eq(s21_strlen(str1), strlen(str1));
}
END_TEST
START_TEST(test_strlen_5) {
  char *str1 = "\0And one more test string";
  ck_assert_int_eq(s21_strlen(str1), strlen(str1));
}
END_TEST
START_TEST(test_strlen_6) {
  char *str1 = "\nA\nn\fd\n o\033n\r\ne\a \tm\no\br\ve...";
  ck_assert_int_eq(s21_strlen(str1), strlen(str1));
}
END_TEST
// <------ strpbrk
START_TEST(test_strpbrk_1) {
  char *str1 = "This is a wheel";
  char *str2 = "eel";
  ck_assert_str_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST
START_TEST(test_strpbrk_2) {
  char *str1 = "This is a wheel";
  char *str2 = "wheel";
  ck_assert_str_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST
START_TEST(test_strpbrk_3) {
  char *str1 = "This is\n a wheel";
  char *str2 = "xyz\n";
  ck_assert_str_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST
START_TEST(test_strpbrk_4) {
  char *str1 = "This is\0 a wheel";
  char *str2 = "eel";
  ck_assert(s21_strpbrk(str1, str2) == NULL || strpbrk(str1, str2) == NULL);
}
END_TEST
START_TEST(test_strpbrk_5) {
  char *str1 = "This is\0 a wheel";
  char *str2 = "wheel";
  ck_assert_str_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST
START_TEST(test_strpbrk_6) {
  char *str1 = "This is a wheel";
  char *str2 = "xyz";
  ck_assert(s21_strpbrk(str1, str2) == NULL || strpbrk(str1, str2) == NULL);
}
END_TEST
START_TEST(test_strpbrk_7) {
  char *str1 = "";
  char *str2 = "xyz";
  ck_assert(s21_strpbrk(str1, str2) == NULL || strpbrk(str1, str2) == NULL);
}
END_TEST
START_TEST(test_strpbrk_8) {
  char *str1 = "This is a wheel";
  char *str2 = "";
  ck_assert(s21_strpbrk(str1, str2) == NULL || strpbrk(str1, str2) == NULL);
}
END_TEST

// <------ stprintf
START_TEST(test_sprintf_1) {
  char buffer[1024] = {0};
  char buffer1[1024] = {0};

  int n = 5;
  unsigned u = 12324;
  float f = -10.49999;
  char str[100] = {"Alice"};
  char sym = 'O';
  s21_sprintf(buffer,
              "int: %10d\nunsigned:%u\nfloat:%+20.5f\nchar*:%s\nchar:%c\n", n,
              u, f, str, sym);
  sprintf(buffer1, "int: %10d\nunsigned:%u\nfloat:%+20.5f\nchar*:%s\nchar:%c\n",
          n, u, f, str, sym);
  ck_assert_str_eq(buffer, buffer1);
}
END_TEST
START_TEST(test_sprintf_2) {
  char buffer[100];
  char buffer1[100];

  int n = 3;
  unsigned u = -12324;
  float f = -0.49999;
  char str[1024] = {"Alice 69235?выа"};
  char sym = '\0';
  s21_sprintf(
      buffer,
      "int: %10.15d\nunsigned:%u\nfloat:%+20.0f\nchar:%c\nchar*:%10.1s\n", n, u,
      f, sym, str);
  sprintf(buffer1,
          "int: %10.15d\nunsigned:%u\nfloat:%+20.0f\nchar:%c\nchar*:%10.1s\n",
          n, u, f, sym, str);
  ck_assert_str_eq(buffer, buffer1);
}
END_TEST
START_TEST(test_sprintf_3) {
  char buffer[4096] = {0};
  char buffer1[4096] = {0};

  int n = -0;
  unsigned u = 1545454;
  double f = 0.49999999999;
  char str[1024] = {"\0\n"};
  char sym = '\n';
  s21_sprintf(buffer,
              "int: %10d\nunsigned:%u\nfloat:%+20.5f\nchar*:%s\nchar:%c\n%%", n,
              u, f, str, sym);
  sprintf(buffer1,
          "int: %10d\nunsigned:%u\nfloat:%+20.5f\nchar*:%s\nchar:%c\n%%", n, u,
          f, str, sym);
  ck_assert_str_eq(buffer, buffer1);
}
END_TEST
START_TEST(test_sprintf_4) {
  char buffer[4096] = {0};
  char buffer1[4096] = {0};

  int n = -10000;
  unsigned u = -897;
  double f = 0.50000000001;
  char str[1024] = {"\0\n"};
  char sym = '%';
  s21_sprintf(buffer,
              "int: %10d\nunsigned:%u\nfloat:%+20.0f\nchar*:%s\nchar:%c\n%%", n,
              u, f, str, sym);
  sprintf(buffer1,
          "int: %10d\nunsigned:%u\nfloat:%+20.0f\nchar*:%s\nchar:%c\n%%", n, u,
          f, str, sym);
  ck_assert_str_eq(buffer, buffer1);
}
END_TEST
START_TEST(test_sprintf_5) {
  char buffer[4096] = {0};
  char buffer1[4096] = {0};

  int n = -9;
  unsigned u = 897;
  float f = 0.5454;
  char str[1024] = {"\0\n"};
  char sym = '%';
  s21_sprintf(buffer,
              "int: % 10d\nunsigned:%u\nfloat:%-+.1f\nchar*:%s\nchar:%c\n%%", n,
              u, f, str, sym);
  sprintf(buffer1,
          "int: % 10d\nunsigned:%u\nfloat:%-+.1f\nchar*:%s\nchar:%c\n%%", n, u,
          f, str, sym);
  ck_assert_str_eq(buffer, buffer1);
}
START_TEST(test_sprintf_6) {
  char buffer[4096];
  char buffer1[4096];

  int n = -9;
  unsigned u = 897;
  float f = 0.5454;
  char str[1024] = {"\0\n"};
  char sym = '%';
  s21_sprintf(buffer, "%- 10d%u%-+.1f%s%c%%", n, u, f, str, sym);
  sprintf(buffer1, "%- 10d%u%-+.1f%s%c%%", n, u, f, str, sym);
  ck_assert_str_eq(buffer, buffer1);
}
END_TEST
START_TEST(test_sprintf_u1) {
  char s21_str[1024];
  char str[1024];
  unsigned long int u1 = 50000;
  const char *formatString = "!!!!%+10hu %+10u %+10lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 50000, 50000, u1),
                   sprintf(str, formatString, 50000, 50000, u1));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u2) {
  char s21_str[1024];
  char str[1024];
  unsigned long int u2 = 65535;
  const char *formatString = "!!!!%-10hu %-10u %-10lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 65535, 65535, u2),
                   sprintf(str, formatString, 65535, 65535, u2));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u3) {
  char s21_str[1024];
  char str[1024];
  unsigned long int u3 = 65536;
  const char *formatString = "!!!!% 0hu % 0u % 0lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 65536, 65536, u3),
                   sprintf(str, formatString, 65536, 65536, u3));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u4) {
  char s21_str[1024];
  char str[1024];
  unsigned long int u4 = 0;
  const char *formatString = "!!!!%.5hu %.5u %.5lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 0, 0, u4),
                   sprintf(str, formatString, 0, 0, u4));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u5) {
  char s21_str[1024];
  char str[1024];
  unsigned long int u5 = 0;
  const char *formatString = "!!!!%.0hu %.0u %.0lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 0, 0, u5),
                   sprintf(str, formatString, 0, 0, u5));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u6) {
  char s21_str[1024];
  char str[1024];
  long int u6 = -50000;
  const char *formatString = "!!!!% -15.10hu % -15.10u % -15.10lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, -50000, -50000, u6),
                   sprintf(str, formatString, -50000, -50000, u6));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u7) {
  char s21_str[1024];
  char str[1024];
  const char *formatString = "!!!!%+ -15.10hu %+ -15.10u!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, -2147483647, -2147483647),
                   sprintf(str, formatString, -2147483647, -2147483647));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u8) {
  char s21_str[1024];
  char str[1024];
  unsigned long int u8 = 2147483647;
  const char *formatString = "!!!!%15.0hu %15.0u %15.0lu!!!!";
  ck_assert_int_eq(
      s21_sprintf(s21_str, formatString, 2147483647, 2147483647, u8),
      sprintf(str, formatString, 2147483647, 2147483647, u8));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u9) {
  char s21_str[1024];
  char str[1024];
  unsigned long int u9 = 2147483648;
  const char *formatString = "!!!!%-15.0hu %-15.0u %-15.0lu!!!!";
  ck_assert_int_eq(
      s21_sprintf(s21_str, formatString, 2147483648, 2147483648, u9),
      sprintf(str, formatString, 2147483648, 2147483648, u9));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u10) {
  char s21_str[1024];
  char str[1024];
  unsigned long int u10 = 2147483650;
  const char *formatString = "!!!!%15.0hu %15.0u %15.0lu!!!!";
  ck_assert_int_eq(
      s21_sprintf(s21_str, formatString, 2147483650, 2147483650, u10),
      sprintf(str, formatString, 2147483650, 2147483650, u10));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u11) {
  char s21_str[1024];
  char str[1024];
  unsigned int u11 = 3147483647;
  unsigned long int lu11 = 3147483647;
  const char *formatString = "!!!!%-15.0hu %-15.0u %-15.0lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, u11, u11, lu11),
                   sprintf(str, formatString, u11, u11, lu11));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u12) {
  char s21_str[1024];
  char str[1024];
  unsigned int u12 = 4294967295;
  unsigned long int lu12 = 4294967295;
  const char *formatString = "!!!!%-25.15hu %-25.15u %-25.15lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, u12, u12, lu12),
                   sprintf(str, formatString, u12, u12, lu12));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u13) {
  char s21_str[1024];
  char str[1024];
  unsigned long int lu13 = 9223372036854775808UL;
  const char *formatString = "!!!!%35.20lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, lu13),
                   sprintf(str, formatString, lu13));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u14) {
  char s21_str[1024];
  char str[1024];
  unsigned long int lu14 = 9223372036854775809UL;
  const char *formatString = "!!!!%-35.20hu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, lu14),
                   sprintf(str, formatString, lu14));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u15) {
  char s21_str[1024];
  char str[1024];
  const char *formatString = "!!!!%-35.20lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, -9223372036854775807UL),
                   sprintf(str, formatString, -9223372036854775807UL));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_u16) {
  char s21_str[1024];
  char str[1024];
  unsigned long int lu16 = 18446744073709551615UL;
  const char *formatString = "!!!!%-35.20lu!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, lu16),
                   sprintf(str, formatString, lu16));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d1) {
  char s21_str[1024];
  char str[1024];
  long long int ld1 = -32769;
  const char *formatString = "!!!!%+10hd %+10d %+10ld!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, -32769, -32769, ld1),
                   sprintf(str, formatString, -32769, -32769, ld1));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d2) {
  char s21_str[1024];
  char str[1024];
  long long int ld2 = -32767;
  const char *formatString = "!!!!%-10hd %-10d %-10ld!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, -32767, -32767, ld2),
                   sprintf(str, formatString, -32767, -32767, ld2));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d3) {
  char s21_str[1024];
  char str[1024];
  long long int ld3 = 32768;
  const char *formatString = "!!!!% 0hd % 0d % 0ld!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 32768, 32768, ld3),
                   sprintf(str, formatString, 32768, 32768, ld3));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d4) {
  char s21_str[1024];
  char str[1024];
  long long int ld4 = 0;
  const char *formatString = "!!!!%.5hd %.5d %.5ld!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 0, 0, ld4),
                   sprintf(str, formatString, 0, 0, ld4));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d5) {
  char s21_str[1024];
  char str[1024];
  long long int ld5 = 0;
  const char *formatString = "!!!!%.0hd %.0d %.0ld!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 0, 0, ld5),
                   sprintf(str, formatString, 0, 0, ld5));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d6) {
  char s21_str[1024];
  char str[1024];
  long long int ld6 = 32769;
  const char *formatString = "!!!!%-25.15hd %-25.15d %-25.15ld!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 32769, 32769, ld6),
                   sprintf(str, formatString, 32769, 32769, ld6));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d7) {
  char s21_str[1024];
  char str[1024];
  long long int ld7 = -2147483000;
  const char *formatString = "!!!!% 25.15hd % 25.15d % 25.15ld!!!!";
  ck_assert_int_eq(
      s21_sprintf(s21_str, formatString, -2147483000, -2147483000, ld7),
      sprintf(str, formatString, -2147483000, -2147483000, ld7));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d8) {
  char s21_str[1024];
  char str[1024];
  long long int ld7 = 2147483647;
  const char *formatString = "!!!!%+25.15hd %+25.15d %+25.15ld!!!!";
  ck_assert_int_eq(
      s21_sprintf(s21_str, formatString, 2147483647, 2147483647, ld7),
      sprintf(str, formatString, 2147483647, 2147483647, ld7));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d9) {
  char s21_str[1024];
  char str[1024];
  long long int ld9 = 3147483647;
  const char *formatString = "!!!!%+25.15hd %+25.15d %+25.15ld!!!!";
  ck_assert_int_eq(
      s21_sprintf(s21_str, formatString, 3147483647, 3147483647, ld9),
      sprintf(str, formatString, 3147483647, 3147483647, ld9));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d10) {
  char s21_str[1024];
  char str[1024];
  long long int ld10 = 9223372036854775808UL;
  const char *formatString = "!!!!%+35.25hd %+35.25d %+35.25ld!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, 9223372036854775808UL,
                               9223372036854775808UL, ld10),
                   sprintf(str, formatString, 9223372036854775808UL,
                           9223372036854775808UL, ld10));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

START_TEST(test_sprintf_d11) {
  char s21_str[1024];
  char str[1024];
  long long int ld11 = -9323372036854775810UL;
  const char *formatString = "!!!!%+- 35.25hd %+- 35.25d %+- 35.25ld!!!!";
  ck_assert_int_eq(s21_sprintf(s21_str, formatString, -9323372036854775810UL,
                               -9323372036854775810UL, ld11),
                   sprintf(str, formatString, -9323372036854775810UL,
                           -9323372036854775810UL, ld11));
  ck_assert_int_eq(strcmp(s21_str, str), 0);
}
END_TEST

void memcharTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_memchr_1);
  tcase_add_test(tc_core, test_memchr_2);
  tcase_add_test(tc_core, test_memchr_3);
  tcase_add_test(tc_core, test_memchr_4);
  tcase_add_test(tc_core, test_memchr_5);
  tcase_add_test(tc_core, test_memchr_6);
}
void memcmpTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_memcmp_1);
  tcase_add_test(tc_core, test_memcmp_2);
  tcase_add_test(tc_core, test_memcmp_3);
  tcase_add_test(tc_core, test_memcmp_4);
  tcase_add_test(tc_core, test_memcmp_5);
  tcase_add_test(tc_core, test_memcmp_6);
}
void memcpyTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_memcpy_1);
  tcase_add_test(tc_core, test_memcpy_2);
  tcase_add_test(tc_core, test_memcpy_3);
  tcase_add_test(tc_core, test_memcpy_4);
  tcase_add_test(tc_core, test_memcpy_5);
  tcase_add_test(tc_core, test_memcpy_6);
}
void strncmpTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strncmp_1);
  tcase_add_test(tc_core, test_strncmp_2);
  tcase_add_test(tc_core, test_strncmp_3);
  tcase_add_test(tc_core, test_strncmp_4);
  tcase_add_test(tc_core, test_strncmp_5);
  tcase_add_test(tc_core, test_strncmp_6);
}
void strncpyTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strncpy_1);
  tcase_add_test(tc_core, test_strncpy_2);
  tcase_add_test(tc_core, test_strncpy_3);
  tcase_add_test(tc_core, test_strncpy_4);
  tcase_add_test(tc_core, test_strncpy_5);
  tcase_add_test(tc_core, test_strncpy_6);
}
void strcspnTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strcspn_1);
  tcase_add_test(tc_core, test_strcspn_2);
  tcase_add_test(tc_core, test_strcspn_3);
  tcase_add_test(tc_core, test_strcspn_4);
  tcase_add_test(tc_core, test_strcspn_5);
  tcase_add_test(tc_core, test_strcspn_6);
}
void strrchrTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strrchr_1);
  tcase_add_test(tc_core, test_strrchr_2);
  tcase_add_test(tc_core, test_strrchr_3);
  tcase_add_test(tc_core, test_strrchr_4);
  tcase_add_test(tc_core, test_strrchr_5);
  tcase_add_test(tc_core, test_strrchr_6);
}
void strstrTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strstr_1);
  tcase_add_test(tc_core, test_strstr_2);
  tcase_add_test(tc_core, test_strstr_3);
  tcase_add_test(tc_core, test_strstr_4);
  tcase_add_test(tc_core, test_strstr_5);
  tcase_add_test(tc_core, test_strstr_6);
}
void strtokTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strtok_1);
  tcase_add_test(tc_core, test_strtok_2);
  tcase_add_test(tc_core, test_strtok_3);
  tcase_add_test(tc_core, test_strtok_4);
  tcase_add_test(tc_core, test_strtok_5);
  tcase_add_test(tc_core, test_strtok_6);
}
void trimTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_trim_1);
  tcase_add_test(tc_core, test_trim_2);
  tcase_add_test(tc_core, test_trim_3);
  tcase_add_test(tc_core, test_trim_4);
  tcase_add_test(tc_core, test_trim_5);
  tcase_add_test(tc_core, test_trim_6);
}
void memsetTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_memset_1);
  tcase_add_test(tc_core, test_memset_2);
  tcase_add_test(tc_core, test_memset_3);
  tcase_add_test(tc_core, test_memset_4);
  tcase_add_test(tc_core, test_memset_5);
  tcase_add_test(tc_core, test_memset_6);
}
void strncatTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strncat_1);
  tcase_add_test(tc_core, test_strncat_2);
  tcase_add_test(tc_core, test_strncat_3);
  tcase_add_test(tc_core, test_strncat_4);
  tcase_add_test(tc_core, test_strncat_5);
  tcase_add_test(tc_core, test_strncat_6);
}
void strchrTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strchr_1);
  tcase_add_test(tc_core, test_strchr_2);
  tcase_add_test(tc_core, test_strchr_3);
  tcase_add_test(tc_core, test_strchr_4);
  tcase_add_test(tc_core, test_strchr_5);
  tcase_add_test(tc_core, test_strchr_6);
}
void to_upperTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_to_upper_1);
  tcase_add_test(tc_core, test_to_upper_2);
  tcase_add_test(tc_core, test_to_upper_3);
  tcase_add_test(tc_core, test_to_upper_4);
  tcase_add_test(tc_core, test_to_upper_5);
  tcase_add_test(tc_core, test_to_upper_6);
}
void to_lowerTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_to_lower_1);
  tcase_add_test(tc_core, test_to_lower_2);
  tcase_add_test(tc_core, test_to_lower_3);
  tcase_add_test(tc_core, test_to_lower_4);
  tcase_add_test(tc_core, test_to_lower_5);
  tcase_add_test(tc_core, test_to_lower_6);
}
void insertTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_insert_1);
  tcase_add_test(tc_core, test_insert_2);
  tcase_add_test(tc_core, test_insert_3);
  tcase_add_test(tc_core, test_insert_4);
  tcase_add_test(tc_core, test_insert_5);
  tcase_add_test(tc_core, test_insert_6);
}
void strerrorTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strerror_1);
  tcase_add_test(tc_core, test_strerror_2);
  tcase_add_test(tc_core, test_strerror_3);
  tcase_add_test(tc_core, test_strerror_4);
  tcase_add_test(tc_core, test_strerror_5);
  tcase_add_test(tc_core, test_strerror_6);
}
void strlenTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strlen_1);
  tcase_add_test(tc_core, test_strlen_2);
  tcase_add_test(tc_core, test_strlen_3);
  tcase_add_test(tc_core, test_strlen_4);
  tcase_add_test(tc_core, test_strlen_5);
  tcase_add_test(tc_core, test_strlen_6);
}
void strpbrkTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_strpbrk_1);
  tcase_add_test(tc_core, test_strpbrk_2);
  tcase_add_test(tc_core, test_strpbrk_3);
  tcase_add_test(tc_core, test_strpbrk_4);
  tcase_add_test(tc_core, test_strpbrk_5);
  tcase_add_test(tc_core, test_strpbrk_6);
  tcase_add_test(tc_core, test_strpbrk_7);
  tcase_add_test(tc_core, test_strpbrk_8);
}
void stprintfTests(TCase *tc_core) {
  tcase_add_test(tc_core, test_sprintf_1);
  tcase_add_test(tc_core, test_sprintf_2);
  tcase_add_test(tc_core, test_sprintf_3);
  tcase_add_test(tc_core, test_sprintf_4);
  tcase_add_test(tc_core, test_sprintf_5);
  tcase_add_test(tc_core, test_sprintf_6);
  tcase_add_test(tc_core, test_sprintf_u1);
  tcase_add_test(tc_core, test_sprintf_u2);
  tcase_add_test(tc_core, test_sprintf_u3);
  tcase_add_test(tc_core, test_sprintf_u4);
  tcase_add_test(tc_core, test_sprintf_u5);
  tcase_add_test(tc_core, test_sprintf_u6);
  tcase_add_test(tc_core, test_sprintf_u7);
  tcase_add_test(tc_core, test_sprintf_u8);
  tcase_add_test(tc_core, test_sprintf_u9);
  tcase_add_test(tc_core, test_sprintf_u10);
  tcase_add_test(tc_core, test_sprintf_u11);
  tcase_add_test(tc_core, test_sprintf_u12);
  tcase_add_test(tc_core, test_sprintf_u13);
  tcase_add_test(tc_core, test_sprintf_u14);
  tcase_add_test(tc_core, test_sprintf_u15);
  tcase_add_test(tc_core, test_sprintf_u16);
  tcase_add_test(tc_core, test_sprintf_d1);
  tcase_add_test(tc_core, test_sprintf_d2);
  tcase_add_test(tc_core, test_sprintf_d3);
  tcase_add_test(tc_core, test_sprintf_d4);
  tcase_add_test(tc_core, test_sprintf_d5);
  tcase_add_test(tc_core, test_sprintf_d6);
  tcase_add_test(tc_core, test_sprintf_d7);
  tcase_add_test(tc_core, test_sprintf_d8);
  tcase_add_test(tc_core, test_sprintf_d9);
  tcase_add_test(tc_core, test_sprintf_d10);
  tcase_add_test(tc_core, test_sprintf_d11);
}
