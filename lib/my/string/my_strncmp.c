/*
** EPITECH PROJECT, 2024
** my_strcmp.c
** File description:
** compares to strings til n chracters
*/

#include <mystring.h>
#include <stdlib.h>


int my_strncmp(char const *s1, char const *s2, int n)
{
    int i;
    int res = 0;

    if (s1 == NULL && s2 == NULL)
        return 0;
    if (s1 == NULL || s2 == NULL)
        return s1 == NULL ? -1 : 1;
    if (n <= 0)
        return 0;
    for (i = 0; i < n && s1[i] && s2[i]; i++) {
        if (s1[i] != s2[i])
            return (unsigned char)s1[i] - (unsigned char)s2[i];
    }
    if (i < n)
        return (unsigned char)s1[i] - (unsigned char)s2[i];
    return res;
}
