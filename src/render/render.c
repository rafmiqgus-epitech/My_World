/*
** EPITECH PROJECT, 2026
** render.c
** File description:
** render orchestration
*/

#include "render.h"
#include "app.h"
#include "assets.h"
#include "map.h"
#include "projection.h"
#include "toolbar.h"

#include <SFML/Graphics/Types.h>
#include <SFML/Graphics/VertexArray.h>
#include <SFML/Graphics/CircleShape.h>
#include <SFML/System/Vector2.h>

static const sfColor SELECTION_COLOR = {255, 64, 64, 255};

bool render(editor_t *editor, assets_t *assets)
{
    sfRenderWindow_drawSprite(editor->window, assets->sky_sprite, NULL);
    draw_tile_textures(editor->window, &editor->map, assets);
    draw_map_wireframe(editor->window, &editor->map);
    draw_selected_point(editor->window, &editor->map,
        editor->map.selected_x, editor->map.selected_y);
    toolbar_render(editor->window);
    return true;
}

bool draw_selected_point(sfRenderWindow *window, const map_t *map,
    int selected_x, int selected_y)
{
    sfVector2f origin;
    sfVector2f point;
    sfCircleShape *marker;

    if (window == NULL || map == NULL || map->tiles == NULL)
        return false;
    origin = get_map_origin(map);
    point = get_projected_point(map, (size_t)selected_x, (size_t)selected_y,
        &origin);
    marker = sfCircleShape_create();
    if (marker == NULL)
        return false;
    sfCircleShape_setRadius(marker, 5.0f);
    sfCircleShape_setFillColor(marker, SELECTION_COLOR);
    sfCircleShape_setOrigin(marker, (sfVector2f){5.0f, 5.0f});
    sfCircleShape_setPosition(marker, point);
    sfRenderWindow_drawCircleShape(window, marker, NULL);
    sfCircleShape_destroy(marker);
    return true;
}
