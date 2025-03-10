/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_float_is_valid
*/

#include <myfloat.h>


int my_float_is_valid(double value)
{
    double_bit_repr_t bit_repr = { .value = value };

    return bit_repr.bits.exponent != 0x7ff;
}
