/*
** EPITECH PROJECT, 2026
** window.c
** File description:
** source file for managing sfml windows
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Types.h>

#include "window.h"

sfRenderWindow *init_editor_window(void)
{
    sfVideoMode mode = (sfVideoMode){WINDOW_W, WINDOW_H, WINDOW_BPP};
    sfUint32 style = (sfClose | sfTitlebar);
    sfContextSettings settings = {0};
    sfRenderWindow *window;

    settings.sRgbCapable = sfTrue;
    window = sfRenderWindow_create(mode, WINDOW_TITLE, style, &settings);
    if (window != NULL)
        sfRenderWindow_setFramerateLimit(window, FPS_LIMIT);
    return window;
}
