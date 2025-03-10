/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** My Library - Int
*/

#include <myint.h>
#include <stdint.h>


int my_unsigned_nb_length(uintmax_t number, unsigned int base)
{
    int count = 0;

    if (number == 0)
        return 1;
    while (number > 0) {
        number /= base;
        count++;
    }
    return count;
}
