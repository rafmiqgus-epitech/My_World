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

bool draw_map(sfRenderWindow *window, const map_t *map);

#endif /* !RENDER_H_ */
