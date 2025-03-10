/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - String
*/

#include <stdio.h>
#include <mystring.h>
#include <stdlib.h>


int my_strlen(char const *str)
{
    const char *current = str;

    if (str == NULL)
        return 0;
    while (*current != 0) {
        current++;
    }
    return (int)(current - str);
}
