/*
** EPITECH PROJECT, 2026
** textures.c
** File description:
** tile texture application and layers
*/

#include "assets.h"
#include "map.h"
#include "projection.h"
#include "render.h"

#include <SFML/Graphics/RenderStates.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>

static void append_quad_vertices(sfVertexArray *va, const sfVertex vertices[4])
{
    sfVertexArray_append(va, vertices[0]);
    sfVertexArray_append(va, vertices[1]);
    sfVertexArray_append(va, vertices[2]);
    sfVertexArray_append(va, vertices[3]);
}

static sfVertex make_textured_vertex(const sfVector2f *position,
    sfVector2f *tex_coords)
{
    return (sfVertex){
        .position = *position,
        .color = sfWhite,
        .texCoords = *tex_coords
    };
}

static void build_quad_vertices(sfVertex vertices[4],
    const sfVector2f corners[4], sfVector2u *size)
{
    sfVector2f tex[4];

    tex[0] = (sfVector2f){0.0f, 0.0f};
    tex[1] = (sfVector2f){(float)size->x, 0.0f};
    tex[2] = (sfVector2f){(float)size->x, (float)size->y};
    tex[3] = (sfVector2f){0.0f, (float)size->y};
    vertices[0] = make_textured_vertex(&corners[0], &tex[0]);
    vertices[1] = make_textured_vertex(&corners[1], &tex[1]);
    vertices[2] = make_textured_vertex(&corners[2], &tex[2]);
    vertices[3] = make_textured_vertex(&corners[3], &tex[3]);
}

static sfVertexArray *get_cell_vertex_array(const sfVector2f corners[4],
    const sfTexture *texture)
{
    sfVertexArray *va = sfVertexArray_create();
    sfVertex vertices[4];
    sfVector2u size;

    if (va == NULL || texture == NULL)
        return NULL;
    size = sfTexture_getSize(texture);
    sfVertexArray_setPrimitiveType(va, sfQuads);
    build_quad_vertices(vertices, corners, &size);
    append_quad_vertices(va, vertices);
    return va;
}

static bool draw_texture_to_cell(sfRenderWindow *window,
    const sfVector2f corners[4], const sfTexture *texture)
{
    sfVertexArray *va;
    sfRenderStates states = sfRenderStates_default();

    if (window == NULL || corners == NULL || texture == NULL)
        return false;
    va = get_cell_vertex_array(corners, texture);
    if (va == NULL)
        return false;
    states.texture = texture;
    states.blendMode = sfBlendNone;
    sfRenderWindow_drawVertexArray(window, va, &states);
    sfVertexArray_destroy(va);
    return true;
}

bool draw_tile_textures(sfRenderWindow *window, const map_t *map,
    const assets_t *assets)
{
    sfVector2f origin;
    sfVector2f corners[4];

    if (window == NULL || map == NULL || assets == NULL || map->tiles == NULL)
        return false;
    origin = get_map_origin(map);
    for (size_t y = 0; y + 1 < map->height; ++y) {
        for (size_t x = 0; x + 1 < map->width; ++x) {
            corners[0] = get_projected_point(map, x, y, &origin);
            corners[1] = get_projected_point(map, x + 1, y, &origin);
            corners[2] = get_projected_point(map, x + 1, y + 1, &origin);
            corners[3] = get_projected_point(map, x, y + 1, &origin);
            if (!draw_texture_to_cell(window, corners, assets->tiles.grass))
                return false;
        }
    }
    return true;
}
