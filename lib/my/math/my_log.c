/*
** EPITECH PROJECT, 2024
** Piscine - My Lib
** File description:
** My Library - Math
*/

#include <mymath.h>


int my_log(double value, int base)
{
    int result = 0;

    if (value == 0.0)
        return 0;
    if (value >= (double)base)
        return my_log_positive(value, base);
    while (value < 1.0f) {
        value *= (double)base;
        result--;
    }
    return result;
}
