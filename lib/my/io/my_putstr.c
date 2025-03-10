/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - IO
*/

#include <myio.h>
#include <mystring.h>
#include <unistd.h>


int my_putstr(char const *str)
{
    write(1, str, my_strlen(str));
    return 0;
}
