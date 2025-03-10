/*
** EPITECH PROJECT, 2024
** Piscine - My Library
** File description:
** Implementation for my_calloc()
*/

#include <mystd.h>
#include <stdlib.h>


void *my_calloc(size_t nmemb, size_t size)
{
    void *res = malloc(nmemb * size);

    for (size_t i = 0; i < nmemb * size; i++) {
        ((char *)res)[i] = 0;
    }
    return res;
}
