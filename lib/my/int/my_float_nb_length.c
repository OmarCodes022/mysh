/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** My Library - Int
*/

#include <myint.h>


int my_float_nb_length(long double number, unsigned int base,
    unsigned char precision)
{
    int int_part = number;

    return my_signed_nb_length(int_part, base) + 1 + precision;
}
