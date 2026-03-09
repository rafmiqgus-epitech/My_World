/*
** EPITECH PROJECT, 2026
** map.c
** File description:
** map model and data lifecycle
*/

#include "map.h"
#include "window.h"
#include "projection.h"

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <SFML/Graphics.h>
#include <math.h>

static void grid_fill(map_t *map, float height)
{
    for (size_t x = 0; x < map->height; ++x) {
        for (size_t y = 0; y < map->width; ++y) {
            map->tiles[x * map->width + y].height = height;
        }
    }
}

bool map_init(map_t *map, unsigned w, unsigned h, float tile_size)
{
    if (map == NULL || w == 0 || h == 0)
        return false;
    map->height = h;
    map->width = w;
    map->tile_size = tile_size;
    map->selected_x = 0;
    map->selected_y = 0;
    map->tiles = malloc(sizeof(tile_t) * map->height * map->width);
    if (!map->tiles) {
        perror("malloc(map)");
        return false;
    }
    grid_fill(map, 0.0f);
    return true;
}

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

void map_destroy(map_t *map)
{
    if (map == NULL)
        return;
    free(map->tiles);
    map->tiles = NULL;
    map->width = 0;
    map->height = 0;
    map->tile_size = 0;
}
