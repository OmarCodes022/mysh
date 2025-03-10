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

static uintmax_t *get_size_hh(va_list args)
{
    uintmax_t *ptr = malloc(sizeof(uintmax_t));
    unsigned char value = (unsigned char)va_arg(args, unsigned int);

    *ptr = value;
    return ptr;
}

static uintmax_t *get_size_h(va_list args)
{
    uintmax_t *ptr = malloc(sizeof(uintmax_t));
    unsigned short value = (unsigned short)va_arg(args, unsigned int);

    *ptr = value;
    return ptr;
}

static uintmax_t *get_size_default(va_list args)
{
    uintmax_t *ptr = malloc(sizeof(uintmax_t));
    unsigned int value = va_arg(args, unsigned int);

    *ptr = value;
    return ptr;
}

static uintmax_t *get_size_l(va_list args)
{
    uintmax_t *ptr = malloc(sizeof(uintmax_t));
    unsigned long value = (unsigned long)va_arg(args, unsigned long);

    *ptr = value;
    return ptr;
}

static uintmax_t *get_size_ll(va_list args)
{
    uintmax_t *ptr = malloc(sizeof(uintmax_t));
    unsigned long long value = va_arg(args, unsigned long long);

    *ptr = value;
    return ptr;
}

static uintmax_t *get_size_j(va_list args)
{
    uintmax_t *ptr = malloc(sizeof(uintmax_t));
    uintmax_t value = (uintmax_t)va_arg(args, uintmax_t);

    *ptr = value;
    return ptr;
}

static uintmax_t *get_size_z(va_list args)
{
    uintmax_t *ptr = malloc(sizeof(uintmax_t));
    size_t value = (size_t)va_arg(args, size_t);

    *ptr = value;
    return ptr;
}

static uintmax_t *get_size_t(va_list args)
{
    uintmax_t *ptr = malloc(sizeof(uintmax_t));
    ptrdiff_t value = (ptrdiff_t)va_arg(args, ptrdiff_t);

    *ptr = *(uintmax_t *)&value;
    return ptr;
}

uintmax_t *get_uint_var_arg(va_list args, length_modifier_t lm)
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
