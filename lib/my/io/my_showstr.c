/*
** EPITECH PROJECT, 2024
** Piscine jour 7
** File description:
** My Library - IO
*/

#include <mystring.h>
#include <stdlib.h>
#include <unistd.h>


static int my_isprint(char c)
{
    return 32 <= c && c <= 126;
}

int my_showstr(char const *str)
{
    const char *current = str;
    char *buffer;
    unsigned long buffer_size = 0;

    if (str == NULL)
        return 0;
    buffer = malloc((my_strlen(str) + 1) * sizeof(char));
    if (buffer == NULL)
        return -1;
    while (*current != '\0') {
        if (my_isprint(*current)) {
            buffer[buffer_size] = *current;
            buffer_size++;
        }
        current++;
    }
    write(1, buffer, buffer_size);
    free(buffer);
    return 0;
}
