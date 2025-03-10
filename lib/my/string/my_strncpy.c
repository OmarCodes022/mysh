/*
** EPITECH PROJECT, 2024
** my_strcpy.c
** File description:
** copies a str inside the dest
*/

#include <mystring.h>
#include <stdlib.h>


char *my_strncpy(char *dest, char const *src, int n)
{
    int i;

    if (dest == NULL || src == NULL)
        return NULL;
    if (n <= 0)
        return NULL;
    for (i = 0; i < n && src[i] != '\0'; i++)
        dest[i] = src[i];
    for (; i < n; i++)
        dest[i] = '\0';
    return dest;
}
