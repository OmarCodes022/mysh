/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** My Library - Int
*/

#include <myint.h>


int my_find_prime_sup(int nb)
{
    if (my_is_prime(nb))
        return nb;
    return my_find_prime_sup(nb + 1);
}
