/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** My Library - Int
*/

#include <myint.h>


static int is_valid_multiplication(int a, int b)
{
    if (b == 0)
        return 1;
    if (b < 0)
        b = -b;
    return -2147483648 / b <= a && a <= 2147483647 / b;
}

int my_compute_power_rec(int nb, int power)
{
    int cumulative_result;

    if (power < 0)
        return 0;
    if (power == 0)
        return 1;
    cumulative_result = my_compute_power_rec(nb, power - 1);
    if (!is_valid_multiplication(nb, cumulative_result))
        return 0;
    return nb * cumulative_result;
}
