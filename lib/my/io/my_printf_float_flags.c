/*
** EPITECH PROJECT, 2024
** Piscine - printf
** File description:
** My Library - IO
*/

#include <my_printf_private.h>
#include <myio.h>
#include <myint.h>
#include <myfloat.h>
#include <mystring.h>
#include <mymath.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdarg.h>


static char *get_string_end(char *str)
{
    while (*str != '\0')
        str++;
    return str - 1;
}

static void strip_trailing_zeros(char *float_repr)
{
    char *repr_end = get_string_end(float_repr);

    while (*repr_end == '0') {
        *repr_end = '\0';
        repr_end--;
    }
    if (*repr_end == '.')
        *repr_end = '\0';
}

static char *treat_g_template(double value, conversion_info_t *conv_info)
{
    int exponent = my_float_get_exp_10(value);
    int precision = conv_info->precision;
    const int force_dot = conv_info->alternate_form;
    char *result;

    if (precision <= 0)
        precision = precision < 0 ? 6 : 1;
    result = precision > exponent && exponent >= -4 ?
        my_float_to_str(value, precision - 1 - exponent, force_dot) :
        my_float_to_str_sci(value, precision - 1, force_dot);
    strip_trailing_zeros(result);
    return result;
}

char *printf_treat_f(va_list args, conversion_info_t *conv_info)
{
    float value = (float)va_arg(args, double);
    int precision = conv_info->precision >= 0 ? conv_info->precision : 6;

    return my_float_to_str(value, precision, conv_info->alternate_form);
}

char *printf_treat_e(va_list args, conversion_info_t *conv_info)
{
    float value = (float)va_arg(args, double);
    int precision = conv_info->precision >= 0 ? conv_info->precision : 6;

    return my_float_to_str_sci(value, precision, conv_info->alternate_form);
}

char *printf_treat_e_maj(va_list args, conversion_info_t *conv_info)
{
    float value = (float)va_arg(args, double);
    int precision = conv_info->precision >= 0 ? conv_info->precision : 6;
    char *result = my_float_to_str_sci(
        value, precision, conv_info->alternate_form
    );

    my_str_replace(result, 'e', 'E');
    return result;
}

char *printf_treat_g(va_list args, conversion_info_t *conv_info)
{
    float value = (float)va_arg(args, double);

    return treat_g_template(value, conv_info);
}

char *printf_treat_g_maj(va_list args, conversion_info_t *conv_info)
{
    float value = (float)va_arg(args, double);
    char *result = treat_g_template(value, conv_info);

    my_strupcase(result);
    return result;
}
