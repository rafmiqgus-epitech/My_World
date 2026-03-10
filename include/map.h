/*
** EPITECH PROJECT, 2026
** map.h
** File description:
** map module header
*/

#ifndef MAP_H_
    #define MAP_H_
    #define DEFAULT_MAP_H 32U
    #define DEFAULT_MAP_W 32U
    #define DEFAULT_TILE_SIZE 25.0f

    #include <stdbool.h>
    #include <SFML/Graphics.h>

typedef struct tile_s {
    float height;
} tile_t;

typedef struct map_s {
    unsigned int width;
    unsigned int height;
    float tile_size;
    tile_t *tiles;
    int selected_x;
    int selected_y;
} map_t;

bool map_init(map_t *map, unsigned w, unsigned h, float tile_size);
void map_destroy(map_t *map);
void map_reset_heights(map_t *map);
bool map_resize(map_t *map, unsigned w, unsigned h);
sfVector2f get_map_origin(const map_t *map);
void get_map_bounds(const map_t *map, float bounds[4]);

#endif /* !MAP_H_ */
