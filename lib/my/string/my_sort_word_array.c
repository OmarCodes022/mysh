/*
** EPITECH PROJECT, 2024
** my_sort_word_array.c
** File description:
** sorts strings in a list
*/

#include <mystring.h>
#include <stdlib.h>
#include <mystring.h>
#include <stdlib.h>

static int find_smallest(char **array, int start)
{
    int smallest = start;

    for (int i = start + 1; array[i]; i++) {
        if (my_strcmp(array[smallest], array[i]) > 0)
            smallest = i;
    }
    return smallest;
}

int my_sort_word_array(char **tab)
{
    char *tmp;
    int smallest_index;

    if (!tab)
        return 0;
    for (int i = 0; tab[i]; i++) {
        smallest_index = find_smallest(tab, i);
        if (i != smallest_index) {
            tmp = tab[i];
            tab[i] = tab[smallest_index];
            tab[smallest_index] = tmp;
        }
    }
    return 0;
}
