/*
** EPITECH PROJECT, 2024
** frame_buffer_drawsquare.c
** File description:
** lib/my/sfml draw a square sgape in the frammeBuffer
*/

#include <mysfml.h>

void framebuffer_drawsquare(frame_buffer_t *fb, unsigned int x,
    unsigned int y, size_color_t *param)
{
    unsigned int index;

    for (unsigned int i = x; i < x + param->size && i < fb->width; i++) {
        for (unsigned int j = y; j < y + param->size
            && j < fb->height; j++) {
            index = (i + j * fb->width) * 4;
            fb->pixels[index] = param->color.r;
            fb->pixels[index + 1] = param->color.g;
            fb->pixels[index + 2] = param->color.b;
            fb->pixels[index + 3] = param->color.a;
        }
    }
}
