/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_str_fill_uint()
*/

#include <mystring.h>
#include <myint.h>
#include <stdint.h>

void my_str_fill_uint(char *str, uint64_t number, const char *base)
{
    unsigned int base_nb = my_strlen(base);
    int nb_length = my_unsigned_nb_length(number, base_nb);

    for (int i = nb_length - 1; i >= 0; i--) {
        str[i] = base[number % base_nb];
        number /= base_nb;
    }
    str[nb_length] = '\0';
}
