/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_int_to_str()
*/

#include <myint.h>
#include <mystring.h>
#include <stdlib.h>


static intmax_t my_abs(intmax_t nb)
{
    return nb < 0 ? - nb : nb;
}

char *my_int_to_str(intmax_t number, const char *base)
{
    unsigned int base_nb = my_strlen(base);
    unsigned int nb_length = my_signed_nb_length(number, base_nb);
    char *result = malloc((nb_length + 1) * sizeof(char));
    char *current = result + nb_length - 1;

    if (number == 0)
        result[0] = '0';
    if (number < 0)
        result[0] = '-';
    while (number != 0) {
        *current = base[my_abs(number % base_nb)];
        number /= base_nb;
        current--;
    }
    result[nb_length] = '\0';
    return result;
}
