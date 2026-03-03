/*
** EPITECH PROJECT, 2026
** isometric.c
** File description:
** 3d-to-2d projection routines
*/

#include "projection.h"

#include <math.h>

sfVector2f project_iso_point(float x, float y, float z)
{
    const float angle_x_rad = 45.0f * (float)M_PI / 180.0f;
    const float angle_y_rad = 35.0f * (float)M_PI / 180.0f;
    sfVector2f point2d = {0.0f, 0.0f};

    point2d.x = cosf(angle_x_rad) * x - cosf(angle_x_rad) * y;
    point2d.y = sinf(angle_y_rad) * y + sinf(angle_y_rad) * x - z;
    return point2d;
}
