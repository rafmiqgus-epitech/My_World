/*
** EPITECH PROJECT, 2026
** mouse.c
** File description:
** mouse interaction handling
*/

#include "my_world.h"
#include "button.h"
#include "input.h"
#include "selection.h"

static void apply_height_delta(map_t *map, float delta)
{
    size_t index;

    if (map == NULL || map->tiles == NULL)
        return;
    index = (size_t)map->selected_y * map->width + (size_t)map->selected_x;
    map->tiles[index].height += delta;
}

static void apply_map_size_button(map_t *map)
{
    if (map == NULL)
        return;
    if (map->width <= 16) {
        map_resize(map, 24, 24);
        return;
    }
    if (map->width <= 24) {
        map_resize(map, 32, 32);
        return;
    }
    map_resize(map, 16, 16);
}

static bool handle_toolbar_click(map_t *map, editor_t *editor,
    const sfVector2f *click_position)
{
    button_action_t action;

    if (!get_clicked_toolbar_button(click_position, &action))
        return false;
    editor->active_button = action;
    if (action == BUTTON_ACTION_RAISE)
        apply_height_delta(map, 0.5f);
    if (action == BUTTON_ACTION_LOWER)
        apply_height_delta(map, -0.5f);
    if (action == BUTTON_ACTION_RESET_MAP)
        map_reset_heights(map);
    if (action == BUTTON_ACTION_MAP_SIZE)
        apply_map_size_button(map);
    return true;
}

void handle_mouse_input(map_t *map, editor_t *editor)
{
    sfVector2f click_position;

    if (map == NULL || editor == NULL)
        return;
    if (editor->event.type != sfEvtMouseButtonPressed)
        return;
    click_position.x = (float)editor->event.mouseButton.x;
    click_position.y = (float)editor->event.mouseButton.y;
    if (handle_toolbar_click(map, editor, &click_position))
        return;
    select_map_corner(map, &click_position);
}
