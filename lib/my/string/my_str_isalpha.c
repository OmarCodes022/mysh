/*
** EPITECH PROJECT, 2024
** my_str_isalpha.c
** File description:
** checks if a string contains only alpahbet letters(A-a)
*/

#include <mystring.h>
#include <stdlib.h>


static int is_alphabetical(char c)
{
    return
        ('a' <= c && c <= 'z') ||
        ('A' <= c && c <= 'Z');
}

int my_str_isalpha(char const *str)
{
    const char *current = str;

    if (!str)
        return 0;
    for (int i = 0; current[i] != '\0'; i++) {
        if (!is_alphabetical(current[i]))
            return 0;
    }
    return 1;
}
