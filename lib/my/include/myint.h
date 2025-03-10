/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - Int
*/

#ifndef LIB_MY_INT_H
    #define LIB_MY_INT_H
    #include <stdint.h>

int my_isneg(int nb);
void my_swap(int *a, int *b);
int my_getnbr(char const *str);
void my_sort_int_array(int *tab, int size);
int my_compute_power_rec(int nb, int power);
int my_compute_square_root(int nb);
int my_is_prime(int nb);
int my_find_prime_sup(int nb);
int my_signed_nb_length(intmax_t number, unsigned int base);
int my_unsigned_nb_length(uintmax_t number, unsigned int base);
int my_float_nb_length(long double number, unsigned int base,
    unsigned char precision);
char *my_int_to_str(intmax_t number, const char *base);
char *my_uint_to_str(uintmax_t number, const char *base);


#endif
