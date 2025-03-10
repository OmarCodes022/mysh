/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - String
*/

#include <mystring.h>
#include <stdlib.h>


static int is_lowercase_letter(char c)
{
    return 'a' <= c && c <= 'z';
}

static int is_uppercase_letter(char c)
{
    return 'A' <= c && c <= 'Z';
}

static int is_alphanumeric(char c)
{
    return
        ('0' <= c && c <= '9') ||
        is_uppercase_letter(c) ||
        is_lowercase_letter(c);
}

char *my_strcapitalize(char *str)
{
    char *current = str;
    int need_capital = 1;

    if (str == NULL)
        return NULL;
    while (*current != '\0') {
        if (need_capital && is_lowercase_letter(*current))
            *current += 'A' - 'a';
        if (!need_capital && is_uppercase_letter(*current))
            *current -= 'A' - 'a';
        need_capital = is_alphanumeric(*current) ? 0 : 1;
        current++;
    }
    return str;
}
