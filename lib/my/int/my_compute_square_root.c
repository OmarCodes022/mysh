/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** My Library - Int
*/

#include <myint.h>


int my_compute_square_root(int nb)
{
    int sum_count = 0;
    int current_sum = 0;

    if (nb < 0)
        return 0;
    for (int i = 1; current_sum < nb; i += 2) {
        if (current_sum > 2147483647 - i)
            return 0;
        current_sum += i;
        sum_count++;
    }
    if (current_sum != nb)
        return 0;
    return sum_count;
}
