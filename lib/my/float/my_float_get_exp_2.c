/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_float_get_exp_2()
*/

#include <myfloat.h>


int my_float_get_exp_2(double value)
{
    double_bit_repr_t bit_repr = { .value = value };

    return (int)bit_repr.bits.exponent - DOUBLE_EXPONENT_BIAS;
}
