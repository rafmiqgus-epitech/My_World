/*
** EPITECH PROJECT, 2026
** app.c
** File description:
** app lifecycle and orchestration
*/

#include "app.h"
#include "map.h"
#include "window.h"
#include "assets.h"

#include <SFML/Graphics/RenderWindow.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

void editor_init(editor_t *editor)
{
    bool map_created = map_init(&editor->map, DEFAULT_MAP_W, DEFAULT_MAP_H,
        DEFAULT_TILE_SIZE);

    srand((unsigned)time(NULL));
    editor->window = init_editor_window();
    editor->clock = sfClock_create();
    editor->fps = 0;
    editor->active_button = BUTTON_ACTION_RAISE;
    editor->running = (editor->window != NULL && editor->clock != NULL
        && map_created);
}

void editor_destroy(editor_t *editor)
{
    if (editor == NULL)
        return;
    if (editor->clock != NULL)
        sfClock_destroy(editor->clock);
    if (editor->window != NULL) {
        sfRenderWindow_close(editor->window);
        sfRenderWindow_destroy(editor->window);
    }
    map_destroy(&editor->map);
}

int editor_run(void)
{
    editor_t editor = {0};
    int loop_exit_code;

    editor_init(&editor);
    if (!assets_init(&editor.assets))
        return EXIT_FAILURE;
    loop_exit_code = editor_loop(&editor);
    editor_destroy(&editor);
    return loop_exit_code;
}
