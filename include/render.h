/*
** EPITECH PROJECT, 2026
** render.h
** File description:
** render module header
*/

#ifndef RENDER_H_
    #define RENDER_H_

    #include <SFML/Graphics.h>
    #include <stdbool.h>
    #include "map.h"
    #include "app.h"
    #include "button.h"
    #include "assert.h"

bool draw_map_wireframe(sfRenderWindow *window, const map_t *map);
bool render(editor_t *editor, assets_t *assets);
bool draw_selected_point(sfRenderWindow *window, const map_t *map,
    int selected_x, int selected_y);
bool draw_tile_textures(sfRenderWindow *window, const map_t *map,
    const assets_t *assets);
void toolbar_render(editor_t *editor);

#endif /* !RENDER_H_ */
