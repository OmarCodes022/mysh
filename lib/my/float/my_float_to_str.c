/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_float_to_str()
*/

#include <myfloat.h>
#include <mystring.h>
#include <mymath.h>
#include <stdlib.h>


static void resize_for_round(char **float_repr)
{
    int repr_size = my_strlen(*float_repr) + 1;
    char *new_float_repr = malloc((repr_size + 1) * sizeof(char));

    new_float_repr[0] = '-';
    for (int i = 0; i < repr_size - 1; i++)
        new_float_repr[i + 1] = (*float_repr)[i];
    new_float_repr[repr_size] = '\0';
    free(*float_repr);
    *float_repr = new_float_repr;
}

static void round_up(char **float_repr_p, int last_index)
{
    char *float_repr = *float_repr_p;
    int has_remainder = 1;
    int is_negative = float_repr[0] == '-';

    while (has_remainder && last_index >= is_negative) {
        if (float_repr[last_index] == '.') {
            last_index--;
            continue;
        }
        has_remainder = float_repr[last_index] == '9';
        float_repr[last_index] = has_remainder ?
            '0' : float_repr[last_index] + 1;
        last_index--;
    }
    if (last_index < is_negative) {
        resize_for_round(float_repr_p);
        (*float_repr_p)[is_negative] = '1';
    }
}

static void manage_negative_float(double *number, char *result, int *i)
{
    result[*i] = '-';
    (*i)++;
    *number = my_float_abs(*number);
}

static void add_comma(char *result, int *i)
{
    (*i)++;
    result[*i] = '.';
}

static char *get_invalid_float(double number)
{
    double_bit_repr_t bit_repr = { .value = number };
    char *result = malloc((bit_repr.bits.sign + 4) * sizeof(char));
    char *current = result;

    if (bit_repr.bits.sign) {
        *current = '-';
        current++;
    }
    if (bit_repr.bits.mantissa == 0)
        my_strcpy(current, "inf");
    else
        my_strcpy(current, "nan");
    return result;
}

static char *float_to_str_safe(double number, int precision, int force_dot)
{
    int is_negative = my_float_isneg(number);
    int comma_placement = my_log(my_float_abs(number), 10) + 1;
    int needs_comma = force_dot || precision > 0;
    int str_length = is_negative + comma_placement + needs_comma + precision;
    char *result = malloc((str_length + 1) * sizeof(char));
    int i = 0;

    if (is_negative)
        manage_negative_float(&number, result, &i);
    number = my_float_single_int(number, 10.0);
    for (; i < str_length; i++) {
        result[i] = (int)number + '0';
        number = (number - (int)number) * 10.0;
        if (needs_comma && i == comma_placement - !is_negative)
            add_comma(result, &i);
    }
    result[str_length] = '\0';
    if ((int)number >= 5)
        round_up(&result, str_length - 1);
    return result;
}

char *my_float_to_str(double number, int precision, int force_dot)
{
    if (!my_float_is_valid(number))
        return get_invalid_float(number);
    return float_to_str_safe(number, precision, force_dot);
}
