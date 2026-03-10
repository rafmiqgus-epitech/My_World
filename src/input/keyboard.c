/*
** EPITECH PROJECT, 2026
** keyboard.c
** File description:
** keyboard controls handling
*/

#include "my_world.h"
#include "input.h"
#include "app.h"

static void move_selection(map_t *map, editor_t *editor, sfKeyCode key)
{
    if (key == sfKeyLeft && map->selected_x > 0)
        map->selected_x -= 1;
    if (key == sfKeyRight && map->selected_x + 1 < (int)editor->map.width)
        map->selected_x += 1;
    if (key == sfKeyUp && map->selected_y > 0)
        map->selected_y -= 1;
    if (key == sfKeyDown && map->selected_y + 1 < (int)editor->map.height)
        map->selected_y += 1;
}

static void change_height(map_t *map, editor_t *editor, sfKeyCode key)
{
    size_t index;
    const float step = 0.5f;

    if (editor->map.tiles == NULL)
        return;
    index = (size_t)map->selected_y * editor->map.width +
        (size_t)map->selected_x;
    if (key == sfKeyZ)
        editor->map.tiles[index].height += step;
    if (key == sfKeyS)
        editor->map.tiles[index].height -= step;
}

void handle_keyboard_input(map_t *map, editor_t *editor)
{
    sfKeyCode key;

    if (editor == NULL)
        return;
    if (editor->event.type != sfEvtKeyPressed)
        return;
    key = editor->event.key.code;
    if (key == sfKeyEscape) {
        editor->running = false;
        return;
    }
    if (key != sfKeyLeft && key != sfKeyRight &&
        key != sfKeyUp && key != sfKeyDown && key != sfKeyZ &&
        key != sfKeyS)
        return;
    move_selection(map, editor, key);
    change_height(map, editor, key);
}
