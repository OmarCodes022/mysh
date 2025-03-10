/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - String
*/

#include <mystring.h>
#include <stdlib.h>


char *my_strupcase(char *str)
{
    char *current = str;

    if (str == NULL)
        return NULL;
    while (*current != '\0') {
        if ('a' <= *current && *current <= 'z')
            *current += 'A' - 'a';
        current++;
    }
    return str;
}
