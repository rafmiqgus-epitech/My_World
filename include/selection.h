/*
** EPITECH PROJECT, 2026
** selection.h
** File description:
** selection module header
*/

#ifndef SELECTION_H_
    #define SELECTION_H_

    #include <stdbool.h>
    #include <SFML/System/Vector2.h>
    #include "map.h"

typedef struct corner_s {
    const map_t *map;
    sfVector2f click;
    sfVector2f origin;
} corner_t;

bool select_map_corner(map_t *map, const sfVector2f *click_position);

#endif /* !SELECTION_H_ */
