/*
** EPITECH PROJECT, 2026
** lifecycle.c
** File description:
** application lifecycle hooks
*/

#include "my_world.h"
#include "app.h"

#include <SFML/Graphics.h>

static void handle_window_events(editor_t *editor)
{
    if (editor->event.type == sfEvtClosed)
        editor->running = false;
    if (editor->event.type != sfEvtKeyPressed)
        return;
    if (editor->event.key.code == sfKeyEscape)
        editor->running = false;
}

static void handle_events(editor_t *editor)
{
    while (sfRenderWindow_pollEvent(editor->window, &editor->event)) {
        handle_window_events(editor);
    }
}

int editor_loop(editor_t *editor)
{
    if (editor == NULL || editor->window == NULL)
        return FAILURE_EXIT;
    while (editor->running && sfRenderWindow_isOpen(editor->window)) {
        handle_events(editor);
        sfRenderWindow_clear(editor->window, sfBlack);
        sfRenderWindow_display(editor->window);
    }
    return SUCCESS_EXIT;
}
