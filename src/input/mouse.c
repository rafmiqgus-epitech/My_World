/*
** EPITECH PROJECT, 2026
** mouse.c
** File description:
** mouse interaction handling
*/

#include "my_world.h"
#include "input.h"
#include "selection.h"

void handle_mouse_input(map_t *map, editor_t *editor)
{
    sfVector2f click_position;

    if (map == NULL || editor == NULL)
        return;
    if (editor->event.type != sfEvtMouseButtonPressed)
        return;
    click_position.x = (float)editor->event.mouseButton.x;
    click_position.y = (float)editor->event.mouseButton.y;
    select_map_corner(map, &click_position);
}
