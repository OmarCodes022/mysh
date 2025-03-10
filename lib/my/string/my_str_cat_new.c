/*
** EPITECH PROJECT, 2025
** my_str_cat_new.c
** File description:
** an str cat where u dont have to care about the sizeof the string u pass
** cus it reallocs to the sizeof 1st str + 2nd str + 1
** and also doesnt have a return cus is edits the actual adress
** so u have to pass the adress of the frist string and a 2nd str
*/

#include <mystring.h>
#include <mystd.h>

void my_str_cat_new(char **str1, char *str2)
{
    int len1 = my_strlen(*str1);
    int len2 = my_strlen(str2);

    if (!str1 || !str2)
        return;
    *str1 = my_realloc(*str1, ((len1 + len2 + 1)), ((len1 + 1)));
    for (int i = 0; i < len2; i++) {
        (*str1)[len1 + i] = str2[i];
    }
    (*str1)[len1 + len2] = '\0';
}
