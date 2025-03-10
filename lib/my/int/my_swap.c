/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** My Library - Int
*/

#include <myint.h>
#include <stdlib.h>


void my_swap(int *a, int *b)
{
    int temp;

    if (a == NULL || b == NULL)
        return;
    temp = *a;
    *a = *b;
    *b = temp;
}
