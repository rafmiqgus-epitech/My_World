/*
** EPITECH PROJECT, 2026
** assets.h
** File description:
** asset
*/

#ifndef ASSETS_H_
    #define ASSETS_H_

    #define ASSET_TILE_GRASS "assets/textures/tiles/grass.jpg"
    #define ASSET_TILE_DIRT "assets/textures/tiles/dirt.jpg"
    #define ASSET_SKY "assets/textures/sky/sky.jpg"

    #include <SFML/Graphics/Types.h>
    #include <stdbool.h>

typedef struct {
    sfTexture *grass;
    sfTexture *dirt;
} tile_textures_t;

typedef struct {
    sfTexture *sky_texture;
    sfSprite *sky_sprite;
    sfFont *ui_font;
    tile_textures_t tiles;
} assets_t;

bool assets_init(assets_t *assets);
void assets_destroy(assets_t *assets);

#endif // !ASSETS_H_
