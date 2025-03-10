/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - IO
*/

#ifndef LIB_MY_IO_H
    #define LIB_MY_IO_H
    #include <stddef.h>
    #include <stdio.h>


void my_putchar(char c);
int my_put_nbr(long long nb);
void my_put_uint_base(unsigned int nb, const char *base);
int my_putstr(char const *str);
int my_showstr(char const *str);
int my_show_word_array(char *const *tab);
int my_showmem(char const *str, int size);
void my_fill_padding(char padding_char, int count);
int my_printf(const char *restrict format, ...);
size_t my_getline(char **buffer, size_t *len, int stream);


#endif
