/*
** EPITECH PROJECT, 2024
** analyze_enents.c
** File description:
** lib/my/sfml
*/

#include <mysfml.h>

void analyse_events(sfRenderWindow *window, sfEvent *event, marvin_t *marvins)
{
    if (event->type == sfEvtClosed) {
        sfRenderWindow_close(window);
        return;
    }
    if (event->type == sfEvtMouseButtonPressed) {
        for (int i = 0; i < 10; i++) {
            manage_mouse_click(window, event, &marvins[i]);
        }
    }
}
