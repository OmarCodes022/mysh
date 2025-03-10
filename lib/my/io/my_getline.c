/*
** EPITECH PROJECT, 2025
** my_getline.c
** File description:
** an implementation for getline function
** takes a the adress of a buffer string(&buffer) and a fd(int) from open
** returns the number of charac wrote in the buffer including a '\n' if there
** returns -1 for the EOF (end of file)
** mallocs the buffer so u have to pass a NULL buffer (IMPORTANT!) <-| !!
** or obviously have it already malloced
** functions included:
** malloc, read.
*/

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <mystd.h>

ssize_t my_getline(char **buffer, size_t *len, int stream)
{
    ssize_t size = 0;
    ssize_t status;
    size_t alloc_size = 10;

    if (*buffer == NULL)
        (*buffer) = malloc(alloc_size * sizeof(char));
    status = read(stream, ((*buffer) + size), 1);
    size += status;
    for (; status > 0 && (*buffer)[size - 1] != '\n';) {
        status = read(stream, ((*buffer) + size), 1);
        size += status;
        if (size >= alloc_size) {
            alloc_size *= 2;
            (*buffer) = my_realloc((*buffer), alloc_size, (alloc_size / 2));
        }
    }
    (*buffer)[size] = '\0';
    return size != 0 ? size : -1;
}
