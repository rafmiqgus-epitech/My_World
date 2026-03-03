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

bool map_init(map_t *map, unsigned w, unsigned h, float tile_size)
{
    if (map == NULL || w == 0 || h == 0)
        return false;
    map->height = h;
    map->width = w;
    map->tile_size = tile_size;
    map->tiles = malloc(sizeof(tile_t) * map->height * map->width);
    if (!map->tiles) {
        perror("malloc(map)");
        return false;
    }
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
