/*
** EPITECH PROJECT, 2026
** render.c
** File description:
** render orchestration
*/

#include "render.h"
#include "app.h"
#include "assets.h"

#include <SFML/Graphics/Types.h>
#include <SFML/Graphics/VertexArray.h>
#include <SFML/System/Vector2.h>

bool render(editor_t *editor, assets_t *assets)
{
    sfRenderWindow_drawSprite(editor->window, assets->sky_sprite, NULL);
    draw_map(editor->window, &editor->map);
    return true;
}
