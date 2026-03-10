/*
** EPITECH PROJECT, 2026
** assets.c
** File description:
** assets manipulation
*/

#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Font.h>
#include <SFML/Graphics/Texture.h>
#include <SFML/Graphics/Types.h>
#include <stdbool.h>
#include <stddef.h>

#include "assets.h"
#include "window.h"

static const char UI_FONT_PATH[] =
    "/usr/share/fonts/truetype/dejavu/"
    "DejaVuSans.ttf";

static bool setup_sky_sprite(assets_t *assets)
{
    sfVector2u size;
    sfVector2f scale;

    assets->sky_sprite = sfSprite_create();
    if (assets->sky_sprite == NULL)
        return false;
    sfSprite_setTexture(assets->sky_sprite, assets->sky_texture, sfTrue);
    size = sfTexture_getSize(assets->sky_texture);
    if (size.x == 0 || size.y == 0)
        return false;
    scale = (sfVector2f){WINDOW_W / (float)size.x, WINDOW_H / (float)size.y};
    sfSprite_setScale(assets->sky_sprite, scale);
    sfSprite_setPosition(assets->sky_sprite, (sfVector2f){0.0f, 0.0f});
    return true;
}

void assets_destroy(assets_t *assets)
{
    if (assets == NULL)
        return;
    if (assets->sky_texture)
        sfTexture_destroy(assets->sky_texture);
    if (assets->sky_sprite)
        sfSprite_destroy(assets->sky_sprite);
    if (assets->ui_font)
        sfFont_destroy(assets->ui_font);
    if (assets->tiles.grass)
        sfTexture_destroy(assets->tiles.grass);
    if (assets->tiles.dirt)
        sfTexture_destroy(assets->tiles.dirt);
}

bool assets_init(assets_t *assets)
{
    if (assets == NULL)
        return false;
    assets->sky_texture = sfTexture_createFromFile(ASSET_SKY, NULL);
    assets->ui_font = sfFont_createFromFile(UI_FONT_PATH);
    assets->tiles.grass = sfTexture_createFromFile(ASSET_TILE_GRASS, NULL);
    assets->tiles.dirt = sfTexture_createFromFile(ASSET_TILE_DIRT, NULL);
    if (assets->sky_texture == NULL || assets->ui_font == NULL ||
        assets->tiles.grass == NULL
        || assets->tiles.dirt == NULL) {
        assets_destroy(assets);
        return false;
    }
    if (!setup_sky_sprite(assets)) {
        assets_destroy(assets);
        return false;
    }
    return true;
}
