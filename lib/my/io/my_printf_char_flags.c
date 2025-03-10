/*
** EPITECH PROJECT, 2024
** Piscine - printf
** File description:
** My Library - IO
*/


#include <my_printf_private.h>
#include <myio.h>
#include <myint.h>
#include <mystring.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdarg.h>


char *printf_treat_c(va_list args, conversion_info_t *conv_info)
{
    char value = (char)va_arg(args, int);
    char *str = malloc(2 * sizeof(char));

    str[0] = value;
    str[1] = '\0';
    return str;
}

char *printf_treat_s(va_list args, conversion_info_t *conv_info)
{
    const char *value = va_arg(args, const char *);

    return my_strdup(value);
}

void printf_treat_n(va_list args, int char_count)
{
    int *nb_ptr = va_arg(args, int *);

    *nb_ptr = char_count;
}

char *printf_treat_percent(va_list args, conversion_info_t *conv_info)
{
    return my_strdup("%");
}
