/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Header file for all math-related functions
*/

#ifndef LIB_MY_MATH_H
    #define LIB_MY_MATH_H
    #define MY_ABS(x) (x < 0 ? -x : x)


int my_log_positive(double value, int base);
int my_log(double value, int base);
double my_pow(double base, int exp);
double my_round(double value, int precision);
int my_max(int a, int b);


#endif
