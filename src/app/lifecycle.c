/*
** EPITECH PROJECT, 2026
** lifecycle.c
** File description:
** application lifecycle hooks
*/

#include "my_world.h"
#include "app.h"

#include <SFML/Graphics.h>

int editor_loop(editor_t *editor)
{
    if (editor == NULL || editor->window == NULL)
        return FAILURE_EXIT;
    while (editor->running && sfRenderWindow_isOpen(editor->window)) {
        while (sfRenderWindow_pollEvent(editor->window, &editor->event)) {
            if (editor->event.type == sfEvtClosed)
                sfRenderWindow_close(editor->window);
        }
        sfRenderWindow_clear(editor->window, sfBlack);
        sfRenderWindow_display(editor->window);
    }
    return SUCCESS_EXIT;
}
