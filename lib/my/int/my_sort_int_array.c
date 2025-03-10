/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** My Library - Int
*/

#include <myint.h>
#include <stdlib.h>


static int find_min_index(int *array, int size, int index_start)
{
    int min_index = index_start;

    for (int j = index_start; j < size; j++)
        if (array[min_index] > array[j])
            min_index = j;
    return min_index;
}

void my_sort_int_array(int *tab, int size)
{
    int min_index;
    int temp;

    if (tab == NULL)
        return;
    if (size <= 0)
        return;
    for (int i = 0; i < size; i++) {
        min_index = find_min_index(tab, size, i);
        temp = tab[i];
        tab[i] = tab[min_index];
        tab[min_index] = temp;
    }
}
