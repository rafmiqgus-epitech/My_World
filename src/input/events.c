/*
** EPITECH PROJECT, 2026
** events.c
** File description:
** event dispatch for window events
*/

#include "app.h"
#include "input.h"

static void handle_window_events(editor_t *editor)
{
    if (editor->event.type == sfEvtClosed)
        editor->running = false;
}

void handle_events(editor_t *editor)
{
    while (sfRenderWindow_pollEvent(editor->window, &editor->event)) {
        handle_window_events(editor);
        handle_keyboard_input(&editor->map, editor);
        handle_mouse_input(&editor->map, editor);
    }
}
