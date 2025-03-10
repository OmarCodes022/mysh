/*
** EPITECH PROJECT, 2024
** my_str_isupper.c
** File description:
** checks if a string contains only maj letters(A)
*/

#include <mystring.h>
#include <stdlib.h>


static int is_upper_letter(char c)
{
    return 'A' <= c && c <= 'Z';
}

int my_str_isupper(char const *str)
{
    const char *current = str;

    if (!str)
        return 0;
    for (int i = 0; current[i] != '\0'; i++) {
        if (!is_upper_letter(current[i]))
            return 0;
    }
    return 1;
}
