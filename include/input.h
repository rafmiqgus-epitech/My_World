/*
** EPITECH PROJECT, 2026
** input.h
** File description:
** input module header
*/

#ifndef INPUT_H_
    #define INPUT_H_

    #include "app.h"
    #include "map.h"
    #include <SFML/Window.h>
    #include <SFML/Graphics.h>

void handle_keyboard_input(map_t *map, editor_t *editor);
void handle_mouse_input(map_t *map, editor_t *editor);
void handle_events(editor_t *editor);

#endif /* !INPUT_H_ */
