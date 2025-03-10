/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Helper file for getting
** correctly sized variadic
** arguments
*/

#include <my_printf_private.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>

static intmax_t *get_size_hh(va_list args)
{
    intmax_t *ptr = malloc(sizeof(intmax_t));
    signed char value = (signed char)va_arg(args, int);

    *ptr = value;
    return ptr;
}

static intmax_t *get_size_h(va_list args)
{
    intmax_t *ptr = malloc(sizeof(intmax_t));
    short value = (short)va_arg(args, int);

    *ptr = value;
    return ptr;
}

static intmax_t *get_size_default(va_list args)
{
    intmax_t *ptr = malloc(sizeof(intmax_t));
    int value = (int)va_arg(args, int);

    *ptr = value;
    return ptr;
}

static intmax_t *get_size_l(va_list args)
{
    intmax_t *ptr = malloc(sizeof(intmax_t));
    long value = (long)va_arg(args, long);

    *ptr = value;
    return ptr;
}

static intmax_t *get_size_ll(va_list args)
{
    intmax_t *ptr = malloc(sizeof(intmax_t));
    long long value = (long long)va_arg(args, long long);

    *ptr = value;
    return ptr;
}

static intmax_t *get_size_j(va_list args)
{
    intmax_t *ptr = malloc(sizeof(intmax_t));
    intmax_t value = (intmax_t)va_arg(args, intmax_t);

    *ptr = value;
    return ptr;
}

static intmax_t *get_size_z(va_list args)
{
    intmax_t *ptr = malloc(sizeof(intmax_t));
    size_t value = (size_t)va_arg(args, size_t);

    *ptr = *(intmax_t *)&value;
    return ptr;
}

static intmax_t *get_size_t(va_list args)
{
    intmax_t *ptr = malloc(sizeof(intmax_t));
    ptrdiff_t value = (ptrdiff_t)va_arg(args, ptrdiff_t);

    *ptr = value;
    return ptr;
}

intmax_t *get_int_var_arg(va_list args, length_modifier_t lm)
{
    switch (lm) {
    case LM_HH:
        return get_size_hh(args);
    case LM_H:
        return get_size_h(args);
    case LM_L:
        return get_size_l(args);
    case LM_LL:
        return get_size_ll(args);
    case LM_J:
        return get_size_j(args);
    case LM_Z:
        return get_size_z(args);
    case LM_T:
        return get_size_t(args);
    default:
        return get_size_default(args);
    }
}
