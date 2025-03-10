/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_float_to_str_sci()
*/

#include <myfloat.h>
#include <mystring.h>
#include <myint.h>
#include <mymath.h>
#include <stdlib.h>


static void append_char(char **current, char to_append)
{
    **current = to_append;
    (*current)++;
}

static void add_initial_digit(char **current, double *number, int needs_comma)
{
    append_char(current, (int)*number + '0');
    if (!needs_comma)
        return;
    append_char(current, '.');
}

static void add_exponent(char **current, int exp)
{
    append_char(current, 'e');
    append_char(current, exp >= 0 ? '+' : '-');
    if (my_signed_nb_length(MY_ABS(exp), 10) < 2)
        append_char(current, '0');
    my_str_fill_uint(*current, MY_ABS(exp), "0123456789");
}

static void round_sci_str_exp(char *sci_str, int precision, int has_comma)
{
    int is_neg = sci_str[0] == '-';
    char *exp_digit_1 = sci_str + precision + is_neg + has_comma + 4;
    char *exp_digit_2 = exp_digit_1 - 1;

    if (*exp_digit_1 == '9') {
        *exp_digit_1 = '0';
        (*exp_digit_2)++;
        return;
    }
    (*exp_digit_1)++;
}

static void round_sci_str_no_precision(char *sci_str, int has_comma)
{
    int is_neg = sci_str[0] == '-';

    if (sci_str[is_neg] != '9') {
        sci_str[is_neg]++;
        return;
    }
    sci_str[is_neg] = '1';
    round_sci_str_exp(sci_str, 0, has_comma);
}

static void round_sci_str(char *sci_str, int precision,
    int is_negative, int has_comma)
{
    char *current = sci_str + is_negative + has_comma + precision;
    int cont_rounding = 1;

    if (precision == 0)
        return round_sci_str_no_precision(sci_str, has_comma);
    while (current > sci_str && cont_rounding) {
        if (*current == '.') {
            current--;
            *current = '1';
            current--;
            break;
        }
        cont_rounding = *current == '9';
        *current = *current == '9' ? '0' : *current + 1;
        current--;
    }
    if (current + !is_negative == sci_str)
        round_sci_str_exp(sci_str, precision, has_comma);
}

char *my_float_to_str_sci(double number, int precision, int force_dot)
{
    int exp = my_float_get_exp_10(number);
    int is_neg = my_float_isneg(number);
    int needs_comma = force_dot || precision > 0;
    int str_length = is_neg + 1 + needs_comma + precision + 4;
    char *result = malloc((str_length + 1) * sizeof(char));
    char *current = result;

    number = my_float_abs(number) * my_pow(10.0, - exp);
    if (is_neg)
        append_char(&current, '-');
    add_initial_digit(&current, &number, needs_comma);
    for (int i = 0; i < precision; i++) {
        number = (number - (int)number) * 10.0;
        append_char(&current, (int)number + '0');
    }
    add_exponent(&current, exp);
    result[str_length] = '\0';
    if ((number - (int)number) * 10 >= 5)
        round_sci_str(result, precision, is_neg, needs_comma);
    return result;
}
