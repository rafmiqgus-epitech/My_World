/*
** EPITECH PROJECT, 2026
** app.h
** File description:
** app module header
*/

#ifndef APP_H_
    #define APP_H_

    #include <SFML/Graphics.h>
    #include <stdbool.h>
    #include <SFML/Graphics/Types.h>
    #include <SFML/System/Vector2.h>
    #include "assets.h"
    #include "button.h"
    #include "map.h"

typedef struct editor_s {
    sfRenderWindow *window;
    sfClock *clock;
    sfEvent event;
    float fps;
    map_t map;
    assets_t assets;
    button_action_t active_button;
    bool running;
} editor_t;

int editor_run(void);
void editor_init(editor_t *editor);
void editor_destroy(editor_t *editor);
int editor_loop(editor_t *editor);

#endif /* !APP_H_ */
