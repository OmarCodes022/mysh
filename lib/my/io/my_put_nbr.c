/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - IO
*/

#include <myio.h>


static void my_put_nbr_recursive(long long nb)
{
    if (nb < 0) {
        my_putchar('-');
        my_put_nbr_recursive(- nb);
        return;
    }
    if (nb > 0) {
        my_put_nbr_recursive(nb / 10);
        my_putchar('0' + nb % 10);
    }
}

int my_put_nbr(long long nb)
{
    if (nb == 0)
        my_putchar('0');
    else
        my_put_nbr_recursive(nb);
    return 0;
}
