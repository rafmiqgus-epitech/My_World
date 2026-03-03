/*
** EPITECH PROJECT, 2026
** render.c
** File description:
** render orchestration
*/

#include "render.h"
#include "projection.h"
#include "window.h"

#include <SFML/Graphics/Types.h>
#include <SFML/Graphics/VertexArray.h>
#include <SFML/System/Vector2.h>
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

static void update_bounds(float bounds[4], const sfVector2f *point)
{
    bounds[0] = fminf(bounds[0], point->x);
    bounds[1] = fmaxf(bounds[1], point->x);
    bounds[2] = fminf(bounds[2], point->y);
    bounds[3] = fmaxf(bounds[3], point->y);
}

static void get_map_bounds(const map_t *map, float bounds[4])
{
    sfVector2f point;
    float width = (float)(map->width - 1) * map->tile_size;
    float height = (float)(map->height - 1) * map->tile_size;

    point = project_iso_point(0.0f, 0.0f, 0.0f);
    bounds[0] = point.x;
    bounds[1] = point.x;
    bounds[2] = point.y;
    bounds[3] = point.y;
    point = project_iso_point(width, 0.0f, 0.0f);
    update_bounds(bounds, &point);
    point = project_iso_point(0.0f, height, 0.0f);
    update_bounds(bounds, &point);
    point = project_iso_point(width, height, 0.0f);
    update_bounds(bounds, &point);
}

static sfVector2f get_map_origin(const map_t *map)
{
    float bounds[4];

    if (map->width == 0 || map->height == 0)
        return (sfVector2f){WINDOW_W / 2.0f, WINDOW_H / 2.0f};
    get_map_bounds(map, bounds);
    return (sfVector2f){
        (WINDOW_W / 2.0f) - ((bounds[0] + bounds[1]) / 2.0f),
        (WINDOW_H / 2.0f) - ((bounds[2] + bounds[3]) / 2.0f)
    };
}

static sfVector2f get_projected_point(const map_t *map, size_t x, size_t y,
    const sfVector2f *origin)
{
    const size_t index = y * map->width + x;
    sfVector2f point = project_iso_point(
        (float)x * map->tile_size,
        (float)y * map->tile_size,
        map->tiles[index].height * map->tile_size);

    point.x += origin->x;
    point.y += origin->y;
    return point;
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

bool draw_map(sfRenderWindow *window, const map_t *map)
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
