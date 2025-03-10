/*
** EPITECH PROJECT, 2024
** my_strcmp.c
** File description:
** compares 2 strings
** and retunrs 0 if equal
** a pos_num if s1 have a higher ascii value
** a neg_num if s2 have a higher ascii value
*/

#include <mystring.h>
#include <stdlib.h>


int my_strcmp(char const *s1, char const *s2)
{
    int i = 0;
    int str_len;

    if (s1 == NULL && s2 == NULL)
        return 0;
    if (s1 == NULL)
        return -1;
    if (s2 == NULL)
        return 1;
    str_len = my_strlen(s1);
    while (s1[i] == s2[i] && i < str_len) {
        i++;
    }
    return s1[i] - s2[i];
}
