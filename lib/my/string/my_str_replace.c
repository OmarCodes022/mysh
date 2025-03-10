/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_str_replace()
*/

#include <mystring.h>
#include <stdlib.h>


void my_str_replace(char *src, char old, char new)
{
    if (src == NULL)
        return;
    while (*src != '\0') {
        if (*src == old)
            *src = new;
        src++;
    }
}
