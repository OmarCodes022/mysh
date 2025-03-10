/*
** EPITECH PROJECT, 2025
** my_strndup.c
** File description:
** my_strndup
*/

#include <stddef.h>
#include <mystring.h>
#include <stdlib.h>

char *my_strndup(const char *str, size_t n)
{
    char *res;

    if (!str || n == 0)
        return NULL;
    res = malloc((n + 1) * sizeof(char));
    res = my_strncpy(res, str, n);
    res[n] = '\0';
    return res;
}
