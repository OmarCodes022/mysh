/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - String
*/

#include <mystring.h>
#include <stdlib.h>


static int matches_pattern(char *src, const char *pattern)
{
    while (*src == *pattern) {
        src++;
        pattern++;
        if (*pattern == '\0')
            return 1;
    }
    return 0;
}

char *my_strstr(char *str, char const *to_find)
{
    const char *pattern = to_find;

    if (str == NULL)
        return NULL;
    if (to_find == NULL || *to_find == '\0')
        return str;
    while (*str != '\0') {
        if (matches_pattern(str, pattern))
            return str;
        str++;
    }
    return NULL;
}
