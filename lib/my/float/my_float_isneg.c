/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation of my_float_isneg()
*/

#include <myfloat.h>


int my_float_isneg(double number)
{
    double_bit_repr_t bit_repr = { .value = number };

    return bit_repr.bits.sign;
}
