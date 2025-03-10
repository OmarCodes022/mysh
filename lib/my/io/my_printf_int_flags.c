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


static char *resize_not_needed(char *res, char *src)
{
    free(res);
    return src;
}

static char *resize_treat_minus(char *res, char **current, int *i)
{
    res[*i] = '-';
    (*current)++;
    (*i)++;
}

static char *resize_num_str(char *src, int new_size, char padding_char)
{
    char *current = src;
    int is_negative = *current == '-';
    char *result = malloc((is_negative + new_size + 1) * sizeof(char));
    int src_size = my_strlen(src);
    int i = 0;

    if (new_size <= src_size)
        return resize_not_needed(result, src);
    if (is_negative)
        resize_treat_minus(result, &current, &i);
    for (; i < new_size - src_size + 2 * is_negative; i++)
        result[i] = padding_char;
    for (; i < is_negative + new_size; i++) {
        result[i] = *current;
        current++;
    }
    result[is_negative + new_size] = '\0';
    free(src);
    return result;
}

char *printf_treat_d(va_list args, conversion_info_t *conv_info)
{
    intmax_t *value = get_int_var_arg(args, conv_info->lm);
    char *result = my_int_to_str(*value, "0123456789");

    free(value);
    if (conv_info->precision < 0)
        return result;
    result = resize_num_str(result, conv_info->precision, '0');
    return result;
}

char *printf_treat_o(va_list args, conversion_info_t *conv_info)
{
    uintmax_t *value = get_uint_var_arg(args, conv_info->lm);
    char *result = my_uint_to_str(*value, "01234567");

    free(value);
    if (conv_info->alternate_form)
        my_str_prepend(&result, "0");
    if (conv_info->precision < 0)
        return result;
    result = resize_num_str(result, conv_info->precision, '0');
    return result;
}

char *printf_treat_x(va_list args, conversion_info_t *conv_info)
{
    uintmax_t *value = get_uint_var_arg(args, conv_info->lm);
    char *result = my_uint_to_str(*value, "0123456789abcdef");

    free(value);
    if (conv_info->alternate_form)
        my_str_prepend(&result, "0x");
    if (conv_info->precision < 0)
        return result;
    result = resize_num_str(result, conv_info->precision, '0');
    return result;
}

char *printf_treat_x_maj(va_list args, conversion_info_t *conv_info)
{
    uintmax_t *value = get_uint_var_arg(args, conv_info->lm);
    char *result = my_uint_to_str(*value, "0123456789ABCDEF");

    free(value);
    if (conv_info->alternate_form)
        my_str_prepend(&result, "0X");
    if (conv_info->precision < 0)
        return result;
    result = resize_num_str(result, conv_info->precision, '0');
    return result;
}

char *printf_treat_u(va_list args, conversion_info_t *conv_info)
{
    uintmax_t *value = get_uint_var_arg(args, conv_info->lm);
    char *result = my_uint_to_str(*value, "0123456789");

    free(value);
    if (conv_info->alternate_form)
        my_str_prepend(&result, "0");
    if (conv_info->precision < 0)
        return result;
    result = resize_num_str(result, conv_info->precision, '0');
    return result;
}
