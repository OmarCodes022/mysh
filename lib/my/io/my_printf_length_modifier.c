/*
** EPITECH PROJECT, 2024
** Piscine - printf
** File description:
** My Library - IO
*/

#include <my_printf_private.h>
#include <myio.h>
#include <stdlib.h>
#include <stdint.h>


static length_modifier_t get_h_length_modifier(const char *restrict format,
    int *i)
{
    if (format[*i] == 'h') {
        (*i)++;
        return LM_HH;
    }
    return LM_H;
}

static length_modifier_t get_l_length_modifier(const char *restrict format,
    int *i)
{
    if (format[*i] == 'l') {
        (*i)++;
        return LM_LL;
    }
    return LM_L;
}

length_modifier_t get_length_modifier(const char *restrict format, int *i)
{
    (*i)++;
    switch (format[*i - 1]) {
    case 'h':
        return get_h_length_modifier(format, i);
    case 'l':
        return get_l_length_modifier(format, i);
    case 'j':
        return LM_J;
    case 'z':
        return LM_Z;
    case 't':
        return LM_T;
    case 'L':
        return LM_L_MAJ;
    default:
        (*i)--;
        return LM_DEFAULT;
    }
}
