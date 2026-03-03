/*
** EPITECH PROJECT, 2026
** window.h
** File description:
** header file for managing sfml windows
*/

#ifndef WINDOW_H_
    #define WINDOW_H_
    #define WINDOW_W 1920.0f
    #define WINDOW_H 1080.0f
    #define WINDOW_BPP 32
    #define WINDOW_TITLE "my_world"
    #define FPS_LIMIT 60

    #include <SFML/Graphics/Types.h>

sfRenderWindow *init_editor_window(void);

#endif // !WINDOW_H_
