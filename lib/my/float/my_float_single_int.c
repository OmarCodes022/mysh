/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_float_single_int()
*/

#include <myfloat.h>


double my_float_single_int(double number, double base)
{
    while (number >= base)
        number /= base;
    return number;
}
