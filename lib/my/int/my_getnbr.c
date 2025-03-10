/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** My Library - Int
*/

#include <myint.h>
#include <stdlib.h>


static int is_digit(char c)
{
    return '0' <= c && c <= '9';
}

static int can_multiply_by_ten(int a)
{
    return a <= 214748364;
}

static int can_add_digit(int a, int b, int is_negative)
{
    return a <= 2147483647 + is_negative - b;
}

static int treat_digit(int *result, char digit, int is_negative)
{
    if (!can_multiply_by_ten(*result))
        return 0;
    *result *= 10;
    if (!can_add_digit(*result, digit - '0', is_negative))
        return 0;
    *result += digit - '0';
    return 1;
}

int my_getnbr(char const *str)
{
    const char *current = str;
    int result = 0;
    int is_negative = 0;

    if (!str)
        return 0;
    while (*current == '+' || *current == '-') {
        if (*current == '-')
            is_negative = !is_negative;
        current++;
    }
    while (is_digit(*current)) {
        if (!treat_digit(&result, *current, is_negative))
            return 0;
        current++;
    }
    return is_negative ? - result : result;
}
