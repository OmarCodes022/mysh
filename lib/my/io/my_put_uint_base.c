/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - IO
*/

#include <myio.h>
#include <mystring.h>


static void my_put_uint_base_recurse(unsigned int nb, const char *base)
{
    int base_number = my_strlen(base);
    unsigned int current_digit = nb % base_number;

    if (nb == 0)
        return;
    my_put_uint_base_recurse(nb / base_number, base);
    my_putchar(base[current_digit]);
}

void my_put_uint_base(unsigned int nb, const char *base)
{
    if (nb == 0) {
        my_putchar(base[0]);
        return;
    }
    my_put_uint_base_recurse(nb, base);
}
