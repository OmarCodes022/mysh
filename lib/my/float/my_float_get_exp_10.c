/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_float_get_exp_10()
*/

#include <myfloat.h>


int my_float_get_exp_10(double value)
{
    double_bit_repr_t bit_repr = { .value = value };
    int exp = bit_repr.bits.exponent - DOUBLE_EXPONENT_BIAS;

    return (int)(exp * BASE_CONVERT_RATIO) - (exp < 0);
}
