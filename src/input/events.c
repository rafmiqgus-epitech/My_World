/*
** EPITECH PROJECT, 2026
** events.c
** File description:
** event dispatch for window events
*/

#include "app.h"

static void handle_window_events(editor_t *editor)
{
    if (editor->event.type == sfEvtClosed)
        editor->running = false;
    if (editor->event.type != sfEvtKeyPressed)
        return;
    if (editor->event.key.code == sfKeyEscape)
        editor->running = false;
}

void handle_events(editor_t *editor)
{
    while (sfRenderWindow_pollEvent(editor->window, &editor->event)) {
        handle_window_events(editor);
    }
}
