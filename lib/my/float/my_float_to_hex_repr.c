/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_float_to_hex_repr()
*/

#include <myfloat.h>
#include <myint.h>
#include <stdint.h>
#include <stdlib.h>


static char *hex_repr_str(int is_neg, int precision, int exp)
{
    return malloc(
        (6 + is_neg + precision + (exp >= 0) + my_signed_nb_length(exp, 10))
        * sizeof(char)
    );
}

static void fill_repr(char **repr, const char *fill_content)
{
    if (repr == NULL || *repr == NULL || fill_content == NULL)
        return;
    while (*fill_content != '\0') {
        **repr = *fill_content;
        (*repr)++;
        fill_content++;
    }
}

static char *mantissa_to_hex(uint64_t mantissa, int precision)
{
    const char *base_16 = "0123456789abcdef";
    char *result = malloc((precision + 1) * sizeof(char));

    mantissa >>= 52 - 4 * precision;
    for (int i = precision - 1; i >= 0; i--) {
        result[i] = base_16[mantissa % 16];
        mantissa /= 16;
    }
    result[precision] = '\0';
    return result;
}

static char *fill_null_exponent(char *start,
    char **current, char *mantissa_repr)
{
        fill_repr(current, "0x0.");
        fill_repr(current, mantissa_repr);
        fill_repr(current, "p+0");
        **current = '\0';
        free(mantissa_repr);
        return start;
}

static void fill_float_info(char **current, char *mantissa_repr,
    int exponent, int needs_comma)
{
    int dec_exponent = exponent - DOUBLE_EXPONENT_BIAS;
    char *exponent_repr = my_int_to_str(dec_exponent, "0123456789");

    fill_repr(current, "0x");
    fill_repr(current, needs_comma ? "1." : "1");
    fill_repr(current, mantissa_repr);
    fill_repr(current, exponent >= 0 ? "p+" : "p");
    fill_repr(current, exponent_repr);
    **current = '\0';
    free(exponent_repr);
    free(mantissa_repr);
}

char *my_float_to_hex_repr(double number, int precision, int force_dot)
{
    double_bit_repr_t bit_repr = { .value = number };
    int exponent = bit_repr.bits.exponent - DOUBLE_EXPONENT_BIAS;
    char *result = hex_repr_str(bit_repr.bits.sign, precision, exponent);
    char *mantissa_repr = mantissa_to_hex(bit_repr.bits.mantissa, precision);
    int needs_comma = force_dot || precision > 0;
    char *current = result;

    if (bit_repr.bits.sign)
        fill_repr(&current, "-");
    if (bit_repr.bits.exponent == 0)
        return fill_null_exponent(result, &current, mantissa_repr);
    fill_float_info(&current, mantissa_repr,
        bit_repr.bits.exponent, needs_comma);
    return result;
}
