/*
** EPITECH PROJECT, 2024
** Piscine - My Lib
** File description:
** My Library - Math
*/

#include <mymath.h>


int my_log_positive(double value, int base)
{
    int result = 0;

    while (value >= (double)base) {
        value /= (double)base;
        result++;
    }
    return result;
}
