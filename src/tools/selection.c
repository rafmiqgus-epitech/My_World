/*
** EPITECH PROJECT, 2026
** selection.c
** File description:
** tile selection and hit detection
*/

#include "my_world.h"
#include "selection.h"
#include "projection.h"

static bool click_hits_corner(const corner_t *ctx, size_t x, size_t y)
{
    sfVector2f point = get_projected_point(ctx->map, x, y,
        &ctx->origin);
    const float select_radius_sq = 6.0f * 6.0f;
    const float dx = point.x - ctx->click.x;
    const float dy = point.y - ctx->click.y;

    return (dx * dx + dy * dy) <= select_radius_sq;
}

static bool find_clicked_corner(const corner_t *ctx, size_t *result_x,
    size_t *result_y)
{
    size_t index = 0;
    size_t x = 0;
    size_t y = 0;
    size_t count;

    if (ctx == NULL || result_x == NULL || result_y == NULL)
        return false;
    count = ctx->map->width * ctx->map->height;
    for (; index < count; ++index) {
        x = index % ctx->map->width;
        y = index / ctx->map->width;
        if (!click_hits_corner(ctx, x, y))
            continue;
        *result_x = x;
        *result_y = y;
        return true;
    }
    return false;
}

bool select_map_corner(map_t *map, const sfVector2f *click_position)
{
    corner_t ctx;
    size_t selected_x;
    size_t selected_y;

    if (map == NULL || map->tiles == NULL || click_position == NULL)
        return false;
    ctx.map = map;
    ctx.click = *click_position;
    ctx.origin = get_map_origin(map);
    if (!find_clicked_corner(&ctx, &selected_x, &selected_y))
        return false;
    map->selected_x = (int)selected_x;
    map->selected_y = (int)selected_y;
    return true;
}
