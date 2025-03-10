/*
** EPITECH PROJECT, 2024
** Piscine - my printf
** File description:
** My Library - IO
*/

#include <myio.h>
#include <my_printf_private.h>
#include <mymath.h>
#include <mystring.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>


static int is_flag_number(char current)
{
    return
        (current == '*') ||
        ('0' <= current && current <= '9');
}

static int get_width(const char *restrict format, int *i, va_list args)
{
    int width;

    if (format[*i] == '*') {
        (*i)++;
        return va_arg(args, int);
    }
    for (width = 0; '0' <= format[*i] && format[*i] <= '9'; (*i)++) {
        width *= 10;
        width += format[*i] - '0';
    }
    return width;
}

static conversion_info_t *create_conv_info(void)
{
    conversion_info_t *info = malloc(sizeof(conversion_info_t));

    info->padding_char = ' ';
    info->adjustment = ADJ_LEFT;
    info->put_sign = 0;
    info->alternate_form = 0;
    info->width = -1;
    info->precision = -1;
    info->lm = LM_DEFAULT;
    return info;
}

static void treat_conv_flags(conversion_info_t *conv_info,
    const char *restrict format, int *i)
{
    for (;; (*i)++) {
        switch (format[*i]) {
        case '0':
        case ' ':
            conv_info->padding_char = format[*i];
            break;
        case '-':
            conv_info->padding_char = ' ';
            conv_info->adjustment = ADJ_RIGHT;
            break;
        case '+':
            conv_info->put_sign = 1;
            break;
        case '#':
            conv_info->alternate_form = 1;
            break;
        default:
            return;
        }
    }
}

static int get_precision(const char *restrict format, int *i, va_list args)
{
    int precision;

    (*i)++;
    if (format[*i] == '*') {
        (*i)++;
        return va_arg(args, int);
    }
    for (precision = 0; '0' <= format[*i] && format[*i] <= '9'; (*i)++) {
        precision *= 10;
        precision += format[*i] - '0';
    }
    return precision;
}

static int put_sign(const char *str, int str_length,
    conversion_info_t *conv_info)
{
    char sign = '+';

    if (str[0] == '-') {
        sign = '-';
        str++;
        str_length--;
    }
    conv_info->width--;
    if (conv_info->padding_char == '0') {
        my_putchar(sign);
        my_fill_padding(conv_info->padding_char,
            conv_info->width - str_length);
        write(1, str, str_length);
        return my_max(conv_info->width + 1, str_length + sign == '-');
    }
    my_fill_padding(conv_info->padding_char,
        conv_info->width - str_length);
    my_putchar(sign);
    write(1, str, str_length);
    return my_max(conv_info->width + 1, str_length + sign == '-');
}

static int print_conversion_result(const char *str,
    int str_length, conversion_info_t *conv_info)
{
    if (conv_info->put_sign)
        return put_sign(str, str_length, conv_info);
    if (conv_info->adjustment == ADJ_RIGHT) {
        write(1, str, str_length);
        my_fill_padding(' ', conv_info->width - str_length);
        return my_max(conv_info->width, str_length);
    }
    if (str[0] == '-' && conv_info->padding_char == '0') {
        str++;
        str_length--;
        conv_info->width--;
        my_putchar('-');
    }
    my_fill_padding(conv_info->padding_char,
        conv_info->width - str_length);
    write(1, str, str_length);
    return
        my_max(conv_info->width, str_length) +
        (str[0] == '-' && conv_info->padding_char == '0');
}

static int treat_flag(const char *restrict format, int *i, va_list args)
{
    flag_func_t current_func = NULL;
    conversion_info_t *conv_info = create_conv_info();
    char *print_str;
    int chars_printed;

    treat_conv_flags(conv_info, format, i);
    if (is_flag_number(format[*i]))
        conv_info->width = get_width(format, i, args);
    if (format[*i] == '.')
        conv_info->precision = get_precision(format, i, args);
    conv_info->lm = get_length_modifier(format, i);
    current_func = printf_get_conversion(format[*i]);
    if (current_func == NULL)
        return -1;
    print_str = current_func(args, conv_info);
    chars_printed = print_conversion_result(print_str,
        my_strlen(print_str), conv_info);
    free(conv_info);
    free(print_str);
    return chars_printed;
}

static void manage_conversion(const char *restrict format,
    va_list args, int *i, int *char_count)
{
    int current_count;
    int i_buffer = *i;
    int length;

    (*i)++;
    if (format[*i] == 'n')
        return printf_treat_n(args, *char_count);
    current_count = treat_flag(format, i, args);
    if (current_count < 0) {
        length = *i - i_buffer + 1;
        write(1, format + i_buffer, length);
        current_count = length;
    }
    *char_count += current_count;
}

int my_printf(const char *restrict format, ...)
{
    va_list args;
    int char_count = 0;

    va_start(args, format);
    for (int i = 0; format[i] != '\0'; i++) {
        if (format[i] == '%') {
            manage_conversion(format, args, &i, &char_count);
            continue;
        }
        my_putchar(format[i]);
        char_count++;
    }
    va_end(args);
    return char_count;
}
