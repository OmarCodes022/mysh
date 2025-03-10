/*
** EPITECH PROJECT, 2024
** my_str_isnum.c
** File description:
** checks if a string has only numbers(1-9)
*/

#include <mystring.h>
#include <stdlib.h>


static int is_numb(char c)
{
    return '0' <= c && c <= '9';
}

int my_str_isnum(char const *str)
{
    const char *current = str;

    if (!str)
        return 0;
    for (int i = 0; current[i] != '\0'; i++) {
        if (!is_numb(current[i]))
            return 0;
    }
    return 1;
}
