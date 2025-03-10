/*
** EPITECH PROJECT, 2025
** display_list.c
** File description:
** prints out  a list
*/

#include <mystring.h>
#include <myio.h>
#include <stdio.h>
#include <stdlib.h>

void display_list(char **tab)
{
    if (!tab) {
        my_printf("(null)\n");
        return;
    }
    for (int i = 0; tab[i] != NULL; i++) {
        my_printf("%s\n", tab[i]);
    }
}
