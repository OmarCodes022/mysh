/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - String
*/

#ifndef LIB_MY_STRING_H
    #define LIB_MY_STRING_H
    #include <stdint.h>
    #include <stddef.h>


char *my_strcpy(char *dest, char const *src);
char *my_strncpy(char *dest, char const *src, int n);
char *my_revstr(char *str);
char *my_strstr(char *str, char const *to_find);
int my_strcmp(char const *s1, char const *s2);
int my_strncmp(char const *s1, char const *s2, int n);
char *my_strupcase(char *str);
char *my_strlowcase(char *str);
char *my_strcapitalize(char *str);
int my_str_isalpha(char const *str);
int my_str_isnum(char const *str);
int my_str_islower(char const *str);
int my_str_isupper(char const *str);
int my_str_isprintable(char const *str);
int my_strlen(char const *str);
char *my_strcat(char *dest, char const *src);
char *my_strncat(char *dest, char const *src, int nb);
char *my_strdup(char const *str);
char **my_str_to_word_array(char *str);
int my_sort_word_array(char **tab);
void my_str_fill_uint(char *str, uint64_t number, const char *base);
void my_str_replace(char *src, char old, char new);
void my_str_prepend(char **src, const char *to_prepend);
void my_str_cpy_new(char **str1, char *str2);
void my_str_cat_new(char **str1, char *str2);
void display_list(char **tab);
void free_array(char **array);
char *my_strchr(char *str, char c);
char **my_str_to_word_array_new(char *str, char *delim);
char *my_strndup(const char *str, size_t n);
int array_size(char **array);
char *my_strpbrk(const char *str, const char *accept);

#endif
