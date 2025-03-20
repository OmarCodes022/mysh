/*
** EPITECH PROJECT, 2025
** my_strpbrk.c
** File description:
** works like strchr but with a str instead of a char
*/

#include <stdlib.h>

int is_special_char(char c, const char *accept)
{
    for (; *accept; accept++)
        if (c == *accept)
            return 1;
    return 0;
}

char *my_strpbrk(const char *str, const char *accept)
{
    for (; *str; str++)
        if (is_special_char(*str, accept))
            return (char *)str;
    return NULL;
}
