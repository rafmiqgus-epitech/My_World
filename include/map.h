/*
** EPITECH PROJECT, 2026
** map.h
** File description:
** map module header
*/

#ifndef MAP_H_
    #define MAP_H_
    #define DEFAULT_MAP_H 64U
    #define DEFAULT_MAP_W 64U
    #define DEFAULT_TILE_SIZE 3.0f

    #include <stdbool.h>

typedef struct tile_s {
    float height;
} tile_t;

typedef struct map_s {
    unsigned int width;
    unsigned int height;
    float tile_size;
    tile_t *tiles;
} map_t;

bool map_init(map_t *map, unsigned w, unsigned h, float tile_size);
void map_destroy(map_t *map);

#endif /* !MAP_H_ */
