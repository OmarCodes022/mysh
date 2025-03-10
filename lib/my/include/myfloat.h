/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Header file for all float
** related functions
*/


#ifndef LIB_MY_FLOAT_H
    #define LIB_MY_FLOAT_H
    #define DOUBLE_EXPONENT_BIAS 1023
    #define BASE_CONVERT_RATIO  0.30102999566
    #include <stdint.h>


typedef union {
    double value;
    struct {
        uint64_t mantissa : 52;
        uint16_t exponent : 11;
        uint8_t sign : 1;
    } bits;
} double_bit_repr_t;


int my_float_isneg(double number);
int my_float_is_valid(double value);
double my_float_abs(double number);
double my_float_single_int(double number, double base);
char *my_float_to_str(double number, int precision, int force_dot);
char *my_float_to_str_sci(double number, int precision, int force_dot);
char *my_float_to_hex_repr(double number, int precision, int force_dot);
int my_float_get_exp_2(double value);
int my_float_get_exp_10(double value);
float my_get_float(const char *str);


#endif
