/*
** EPITECH PROJECT, 2024
** Piscine - my printf
** File description:
** My Library - IO
*/

#ifndef LIB_MY_MY_PRINTF_PRIVATE_H
    #define LIB_MY_MY_PRINTF_PRIVATE_H
    #include <stdarg.h>
    #include <stdint.h>


typedef enum {
    LM_HH,
    LM_H,
    LM_DEFAULT,
    LM_L,
    LM_LL,
    LM_J,
    LM_Z,
    LM_T,
    LM_L_MAJ
} length_modifier_t;

typedef enum {
    ADJ_LEFT,
    ADJ_RIGHT
} adjustment_t;

typedef struct {
    char padding_char;
    adjustment_t adjustment;
    int put_sign;
    int alternate_form;
    int width;
    int precision;
    length_modifier_t lm;
} conversion_info_t;

typedef char *(*flag_func_t)(va_list, conversion_info_t *);

// ---------------------- Flag functions ---------------------- :
// char / string flags:
char *printf_treat_c(va_list args, conversion_info_t *conv_info);
char *printf_treat_s(va_list args, conversion_info_t *conv_info);
char *printf_treat_percent(va_list args, conversion_info_t *conv_info);

// int flags:
char *printf_treat_d(va_list args, conversion_info_t *conv_info);
char *printf_treat_o(va_list args, conversion_info_t *conv_info);
char *printf_treat_x(va_list args, conversion_info_t *conv_info);
char *printf_treat_x_maj(va_list args, conversion_info_t *conv_info);
char *printf_treat_u(va_list args, conversion_info_t *conv_info);

// float flags:
char *printf_treat_f(va_list args, conversion_info_t *conv_info);
char *printf_treat_e(va_list args, conversion_info_t *conv_info);
char *printf_treat_e_maj(va_list args, conversion_info_t *conv_info);
char *printf_treat_g(va_list args, conversion_info_t *conv_info);
char *printf_treat_g_maj(va_list args, conversion_info_t *conv_info);

// hex flags:
char *printf_treat_p(va_list args, conversion_info_t *conv_info);
char *printf_treat_a(va_list args, conversion_info_t *conv_info);
char *printf_treat_a_maj(va_list args, conversion_info_t *conv_info);

// utility functions:
flag_func_t printf_get_conversion(char c);
length_modifier_t get_length_modifier(const char *restrict format, int *i);
intmax_t *get_int_var_arg(va_list args, length_modifier_t lm);
uintmax_t *get_uint_var_arg(va_list args, length_modifier_t lm);
int my_print_double(double value, int precision, int strip_zeros);
int my_print_double_sci(double value, int precision, char exp_display);
void printf_treat_n(va_list args, int char_count);


#endif
