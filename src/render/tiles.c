/*
** EPITECH PROJECT, 2026
** tiles.c
** File description:
** tile wireframe and fill drawing
*/

#include "my_world.h"
#include "render.h"
#include "projection.h"
#include "window.h"
#include "render.h"

#include <math.h>

static sfVertexArray *create_line(const sfVector2f *point1,
    const sfVector2f *point2)
{
    sfVertexArray *vertex_array = sfVertexArray_create();
    sfVertex vertex1;
    sfVertex vertex2;

    if (vertex_array == NULL)
        return NULL;
    vertex1 = (sfVertex){.position = *point1, .color = sfBlack};
    vertex2 = (sfVertex){.position = *point2, .color = sfBlack};
    sfVertexArray_append(vertex_array, vertex1);
    sfVertexArray_append(vertex_array, vertex2);
    sfVertexArray_setPrimitiveType(vertex_array, sfLines);
    return vertex_array;
}

static void draw_line_if_valid(sfRenderWindow *window,
    const sfVector2f *point_a, const sfVector2f *point_b)
{
    sfVertexArray *line = create_line(point_a, point_b);

    if (line == NULL)
        return;
    sfRenderWindow_drawVertexArray(window, line, NULL);
    sfVertexArray_destroy(line);
}

static void draw_cell_links(sfRenderWindow *window, const map_t *map,
    size_t index, const sfVector2f *origin)
{
    const size_t x = index % map->width;
    const size_t y = index / map->width;
    sfVector2f current = get_projected_point(map, x, y, origin);
    sfVector2f below;
    sfVector2f right;

    if (y + 1 < map->height) {
        below = get_projected_point(map, x, y + 1, origin);
        draw_line_if_valid(window, &current, &below);
    }
    if (x + 1 < map->width) {
        right = get_projected_point(map, x + 1, y, origin);
        draw_line_if_valid(window, &current, &right);
    }
}

bool draw_map_wireframe(sfRenderWindow *window, const map_t *map)
{
    sfVector2f origin;
    size_t count;

    if (window == NULL || map == NULL || map->tiles == NULL)
        return false;
    origin = get_map_origin(map);
    count = map->width * map->height;
    for (size_t index = 0; index < count; ++index)
        draw_cell_links(window, map, index, &origin);
    return true;
}
