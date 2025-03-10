/*
** EPITECH PROJECT, 2024
** my_str_islower.c
** File description:
** checks if a string has only miniscule alpha letters(a)
*/

#include <mystring.h>
#include <stdlib.h>


static int is_miniscule(char c)
{
    return 'a' <= c && c <= 'z';
}

int my_str_islower(char const *str)
{
    const char *current = str;

    if (!str)
        return 0;
    for (int i = 0; current[i] != '\0'; i++) {
        if (!is_miniscule(current[i]))
            return 0;
    }
    return 1;
}
