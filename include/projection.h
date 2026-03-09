/*
** EPITECH PROJECT, 2026
** projection.h
** File description:
** projection module header
*/

#ifndef PROJECTION_H_
    #define PROJECTION_H_

    #include <SFML/Graphics.h>
    #include "map.h"

sfVector2f project_iso_point(float x, float y, float z);
sfVector2f get_projected_point(const map_t *map, size_t x, size_t y,
    const sfVector2f *origin);

#endif /* !PROJECTION_H_ */
