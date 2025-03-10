/*
** EPITECH PROJECT, 2024
** manage_mouse_click.c
** File description:
** lib/my/sfml
*/

#include <mysfml.h>
#include <myio.h>

void manage_mouse_click(sfRenderWindow *window,
    sfEvent *event, marvin_t *marvin)
{
    sfFloatRect marvinBounds = sfSprite_getGlobalBounds(marvin->sprite);

    if (event->mouseButton.button == sfMouseLeft) {
        if (sfFloatRect_contains(&marvinBounds,
            event->mouseButton.x, event->mouseButton.y)) {
            marvin->killed = 1;
            my_printf("Marvin was clicked\n");
        }
    }
}
