/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - IO
*/

#include <myio.h>
#include <unistd.h>


void my_putchar(char c)
{
    write(1, &c, 1);
}
