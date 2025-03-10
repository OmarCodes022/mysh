/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - String
*/

#include <mystring.h>
#include <stdlib.h>

char *my_strncat(char *dest, char const *src, int nb)
{
    char *current_dest = dest + my_strlen(dest);
    const char *current_src = src;

    if (dest == NULL || src == NULL)
        return dest;
    while (*current_src != '\0' && (int)(current_src - src) < nb) {
        *current_dest = *current_src;
        current_dest++;
        current_src++;
    }
    *current_dest = '\0';
    return dest;
}
