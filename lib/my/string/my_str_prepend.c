/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_str_prepend()
*/

#include <mystring.h>
#include <stdlib.h>


void my_str_prepend(char **src, const char *to_prepend)
{
    int j = 0;
    char *new = malloc((my_strlen(*src) + my_strlen(to_prepend) + 1)
        * sizeof(char));

    for (int i = 0; to_prepend[i] != '\0'; i++) {
        new[j] = to_prepend[i];
        j++;
    }
    for (int i = 0; (*src)[i] != '\0'; i++) {
        new[j] = (*src)[i];
        j++;
    }
    new[j] = '\0';
    free(*src);
    *src = new;
}
