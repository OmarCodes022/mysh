/*
** EPITECH PROJECT, 2024
** Piscine jour 8
** File description:
** My Library - IO
*/

#include <myio.h>
#include <mystring.h>
#include <stdlib.h>


int my_show_word_array(char *const *tab)
{
    char **current = (char **)tab;

    while (*current != NULL) {
        my_putstr(*current);
        my_putchar('\n');
        current++;
    }
    return 0;
}
