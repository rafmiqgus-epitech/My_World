/*
** EPITECH PROJECT, 2026
** map.c
** File description:
** map model and data lifecycle
*/

#include "map.h"

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

static void grid_fill(map_t *map, float height)
{
    for (size_t x = 0; x < map->height; ++x) {
        for (size_t y = 0; y < map->width; ++y) {
            map->tiles[x * map->width + y].height = height;
        }
    }
}

static bool allocate_map_tiles(map_t *map, unsigned w, unsigned h,
    float tile_size)
{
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
    return true;
}

static void restore_map_state(map_t *map, const map_t *previous)
{
    *map = *previous;
}

bool map_init(map_t *map, unsigned w, unsigned h, float tile_size)
{
    if (map == NULL || w == 0 || h == 0)
        return false;
    if (!allocate_map_tiles(map, w, h, tile_size))
        return false;
    grid_fill(map, 0.0f);
    return true;
}

void map_reset_heights(map_t *map)
{
    if (map == NULL || map->tiles == NULL)
        return;
    grid_fill(map, 0.0f);
}

bool map_resize(map_t *map, unsigned w, unsigned h)
{
    map_t previous;

    if (map == NULL || w == 0 || h == 0)
        return false;
    previous = *map;
    map->tiles = NULL;
    if (!allocate_map_tiles(map, w, h, previous.tile_size)) {
        restore_map_state(map, &previous);
        return false;
    }
    free(previous.tiles);
    grid_fill(map, 0.0f);
    return true;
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
