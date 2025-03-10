/*
** EPITECH PROJECT, 2024
** Piscine - My Lib
** File description:
** My Library - IO
*/

#include <myio.h>


void my_fill_padding(char padding_char, int count)
{
    for (int i = 0; i < count; i++)
        my_putchar(padding_char);
}
