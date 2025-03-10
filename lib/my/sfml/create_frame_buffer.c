/*
** EPITECH PROJECT, 2024
** create_frame_buffer.c
** File description:
** lib/my/sfml create a frammeBuffer
*/

#include <mysfml.h>
#include <stdlib.h>

frame_buffer_t *framebuffer_create(int height, int width)
{
    frame_buffer_t *fb = malloc(sizeof(frame_buffer_t));

    fb->height = height;
    fb->width = width;
    fb->pixels = malloc(height * width * 4);
    return fb;
}
