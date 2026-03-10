/*
** EPITECH PROJECT, 2026
** grid.c
** File description:
** tile grid generation helpers
*/

#include "map.h"
#include "projection.h"
#include "window.h"

#include <math.h>

static void update_bounds(float bounds[4], const sfVector2f *point)
{
    bounds[0] = fminf(bounds[0], point->x);
    bounds[1] = fmaxf(bounds[1], point->x);
    bounds[2] = fminf(bounds[2], point->y);
    bounds[3] = fmaxf(bounds[3], point->y);
}

void get_map_bounds(const map_t *map, float bounds[4])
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

sfVector2f get_map_origin(const map_t *map)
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
