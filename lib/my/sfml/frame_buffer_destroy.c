/*
** EPITECH PROJECT, 2024
** create_framme_buffer.c
** File description:
** lib/my/sfml destroy a frammeBuffer
*/

#include <mysfml.h>
#include <stdlib.h>

void framebuffer_destroy(frame_buffer_t *fb)
{
    if (fb == NULL)
        return;
    free(fb->pixels);
    free(fb);
}
