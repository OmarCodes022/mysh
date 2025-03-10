/*
** EPITECH PROJECT, 2024
** my_printf_hex_flags.c
** File description:
** my_printf_hex_flags
*/

#include <my_printf_private.h>
#include <myint.h>
#include <myfloat.h>
#include <mystring.h>
#include <stdlib.h>


char *printf_treat_p(va_list args, conversion_info_t *conv_info)
{
    uint64_t pointer_addr = va_arg(args, uint64_t);
    char *result;

    if (pointer_addr == 0)
        return my_strdup("(nil)");
    result = malloc(3 + my_unsigned_nb_length(pointer_addr, 16));
    result[0] = '0';
    result[1] = 'x';
    my_str_fill_uint(result + 2, pointer_addr, "0123456789abcdef");
    return result;
}

char *printf_treat_a(va_list args, conversion_info_t *conv_info)
{
    double value = va_arg(args, double);
    int precision = conv_info->precision >= 0 ? conv_info->precision : 6;

    return my_float_to_hex_repr(value, precision, conv_info->alternate_form);
}

char *printf_treat_a_maj(va_list args, conversion_info_t *conv_info)
{
    double value = va_arg(args, double);
    int precision = conv_info->precision >= 0 ? conv_info->precision : 6;
    const int force_dot = conv_info->alternate_form;
    char *hex_repr = my_float_to_hex_repr(value, precision, force_dot);

    my_strupcase(hex_repr);
    return hex_repr;
}
