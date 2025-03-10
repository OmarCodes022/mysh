/*
** EPITECH PROJECT, 2024
** sfml_helper_funcs.c
** File description:
** helper funcs for sfml
*/

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Texture.h>
#include <SFML/Graphics/Sprite.h>
#include <stdlib.h>
#include <mysfml.h>

sfRenderWindow *initialize_window(int height, int width, char *window_name)
{
    sfVideoMode videomode = {height, width, 128};
    sfRenderWindow *window = sfRenderWindow_create
        (videomode, window_name, sfResize | sfClose, NULL);

    return window;
}

sfSprite *create_sprite(sfTexture *texture, sfIntRect *rect,
    int sfTrue_or_sfFalse)
{
    sfSprite *sprite = sfSprite_create();

    if (rect) {
        sfSprite_setTextureRect(sprite, *rect);
    }
    sfSprite_setTexture(sprite, texture, sfTrue_or_sfFalse);
    return sprite;
}

void cleanup(frame_buffer_t *fb, sfTexture *text,
    sfSprite *sprite, sfClock *clock)
{
    if (fb != NULL)
        framebuffer_destroy(fb);
    if (text != NULL)
        sfTexture_destroy(text);
    if (sprite != NULL)
        sfSprite_destroy(sprite);
    if (clock != NULL)
        sfClock_destroy(clock);
}
