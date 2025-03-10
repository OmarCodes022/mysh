/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_printf_get_conversion()
*/

#include <my_printf_private.h>
#include <stdlib.h>


static flag_func_t get_hex_flag(char flag)
{
    switch (flag) {
    case 'p':
        return printf_treat_p;
    case 'a':
        return printf_treat_a;
    case 'A':
        return printf_treat_a_maj;
    default:
        return NULL;
    }
}

static flag_func_t get_float_flag(char flag)
{
    switch (flag) {
    case 'a':
        return printf_treat_a;
    case 'f':
    case 'F':
        return printf_treat_f;
    case 'e':
        return printf_treat_e;
    case 'E':
        return printf_treat_e_maj;
    case 'g':
        return printf_treat_g;
    case 'G':
        return printf_treat_g_maj;
    default:
        return get_hex_flag(flag);
    }
}

static flag_func_t get_int_flag(char flag)
{
    switch (flag) {
    case 'd':
    case 'i':
        return printf_treat_d;
    case 'o':
        return printf_treat_o;
    case 'x':
        return printf_treat_x;
    case 'X':
        return printf_treat_x_maj;
    case 'u':
        return printf_treat_u;
    default:
        return get_float_flag(flag);
    }
}

static flag_func_t get_char_flag(char flag)
{
    switch (flag) {
    case 'c':
        return printf_treat_c;
    case 's':
        return printf_treat_s;
    case '%':
        return printf_treat_percent;
    default:
        return get_int_flag(flag);
    }
}

flag_func_t printf_get_conversion(char c)
{
    return get_char_flag(c);
}
