/*
** EPITECH PROJECT, 2025
** my_get_float.c
** File description:
** my get float function
*/

#include <stdio.h>
#include <stdlib.h>

int my_char_is_digit(char a)
{
    if ('0' <= a && a <= '9')
        return 1;
    return 0;
}

float parse_float(char **str, float *result, int *is_decimal,
    float *decimal_factor)
{
    if (my_char_is_digit(**str)) {
        if (*is_decimal) {
            *result += (**str - '0') * *decimal_factor;
            *decimal_factor *= 0.1f;
        } else {
            *result = *result * 10.0f + (**str - '0');
        }
    } else if (**str == '.' && !*is_decimal) {
        *is_decimal = 1;
    } else {
        return 0;
    }
    (*str)++;
    return 1;
}

float my_get_float(char *str)
{
    int sign = 1;
    float result = 0.0f;
    float decimal_factor = 0.1f;
    int is_decimal = 0;

    if (str == NULL || *str == '\0')
        return 0.0f;
    while (*str == ' ' || *str == '\t')
        str++;
    while (*str == '-' || *str == '+') {
        if (*str == '-')
            sign = -1;
        str++;
    }
    while (*str != '\0') {
        if (!parse_float(&str, &result, &is_decimal, &decimal_factor))
            return sign * result;
    }
    return sign * result;
}
