/*
** EPITECH PROJECT, 2024
** my_str_isprintable.c
** File description:
** checks if a string is printable
*/

#include <mystring.h>
#include <stdlib.h>

static int is_printable(char c)
{
    return 32 <= c && c <= 126;
}

int my_str_isprintable(char const *str)
{
    const char *current = str;

    if (!str)
        return 0;
    for (int i = 0; current[i] != '\0'; i++) {
        if (!is_printable(current[i]))
            return 0;
    }
    return 1;
}
