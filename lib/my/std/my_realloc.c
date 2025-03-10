/*
** EPITECH PROJECT, 2024
** my_realloc.c
** File description:
** realloc a ptr
*/

#include <mystd.h>
#include <stdlib.h>


void *my_realloc(void *ptr, size_t new_size, size_t old_size)
{
    void *res;

    if (new_size <= old_size)
        return ptr;
    res = malloc(new_size);
    for (size_t i = 0; i < old_size; i++) {
        ((char *)res)[i] = ((char *)ptr)[i];
    }
    free(ptr);
    return res;
}
