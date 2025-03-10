/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_float_abs()
*/

#include <myfloat.h>


double my_float_abs(double number)
{
    double_bit_repr_t bit_repr = { .value = number };

    bit_repr.bits.sign = 0;
    return bit_repr.value;
}
