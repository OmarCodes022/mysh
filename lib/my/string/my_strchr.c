/*
** EPITECH PROJECT, 2025
** my_strchr.c
** File description:
** my_strchr
*/

#include <stdlib.h>

char *my_strchr(char *str, char c)
{
    while (*str) {
        if (*str == c)
            return str;
        str++;
    }
    return (c == '\0') ? str : NULL;
}
