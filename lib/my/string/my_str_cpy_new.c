/*
** EPITECH PROJECT, 2025
** my_str_cpy_new.c
** File description:
** an str cpy where it realloc to the sizeof the 2nd str
** and overites the 1st str by the 2nd
** also no return, so u have to pass the str1 u want to overwrite and a 2nd str
** lol i just realized this is just an strdup
*/

#include <mystring.h>
#include <mystd.h>

void my_str_cpy_new(char **str1, char *str2)
{
    int len2 = my_strlen(str2);

    *str1 = my_realloc(*str1, (len2 + 1), 0);
    for (int i = 0; i < len2; i++) {
        (*str1)[i] = str2[i];
    }
    (*str1)[len2] = '\0';
}
