/*
** EPITECH PROJECT, 2024
** Piscine - My Lib
** File description:
** My Library - Math
*/

#include <mymath.h>


static double my_pow_negative_exp(double base, int exp)
{
    double result = 1.0;

    for (int i = 0; i > exp; i--)
        result /= base;
    return result;
}

static double my_pow_positive_exp(double base, int exp)
{
    double result = 1.0;

    for (int i = 0; i < exp; i++)
        result *= base;
    return result;
}

double my_pow(double base, int exp)
{
    if (exp < 0)
        return my_pow_negative_exp(base, exp);
    return my_pow_positive_exp(base, exp);
}
