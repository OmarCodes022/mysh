/*
** EPITECH PROJECT, 2024
** my_revstr.c
** File description:
** inverses a string (hello -> olleh)
*/

#include <mystring.h>
#include <stdlib.h>
#include <stdio.h>


static void swap_values(char *a, char *b)
{
    char temp = *a;

    *a = *b;
    *b = temp;
}

char *my_revstr(char *str)
{
    int str_len = my_strlen(str);
    int y = (str_len - 1);

    if (str == NULL)
        return NULL;
    for (int i = 0; i < (str_len / 2); i++) {
        swap_values(&str[i], &str[y--]);
    }
    return str;
}
