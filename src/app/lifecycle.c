/*
** EPITECH PROJECT, 2026
** lifecycle.c
** File description:
** application lifecycle hooks
*/

#include "my_world.h"
#include "app.h"
#include "render.h"
#include "input.h"

#include <SFML/Graphics.h>

// static const sfColor SKY_BLUE = {130, 200, 229, 255};

int editor_loop(editor_t *editor)
{
    if (editor == NULL || editor->window == NULL)
        return FAILURE_EXIT;
    while (editor->running && sfRenderWindow_isOpen(editor->window)) {
        handle_events(editor);
        sfRenderWindow_clear(editor->window, sfBlack);
        render(editor, &editor->assets);
        sfRenderWindow_display(editor->window);
    }
    return SUCCESS_EXIT;
}
