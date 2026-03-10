/*
** EPITECH PROJECT, 2026
** toolbar.c
** File description:
** very simple toolbar prototype
*/

#include "window.h"

#include <SFML/Graphics/RectangleShape.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/System/Vector2.h>

static void draw_toolbar_button(sfRenderWindow *window, float x, float y,
    const sfColor *color)
{
    sfRectangleShape *button = sfRectangleShape_create();

    if (button == NULL)
        return;
    sfRectangleShape_setSize(button, (sfVector2f){120.0f, 36.0f});
    sfRectangleShape_setPosition(button, (sfVector2f){x, y});
    sfRectangleShape_setFillColor(button, *color);
    sfRenderWindow_drawRectangleShape(window, button, NULL);
    sfRectangleShape_destroy(button);
}

void toolbar_render(sfRenderWindow *window)
{
    const float button_margin = 8.0f;
    const float button_x = 16.0f;
    const float first_button_y = 12.0f;
    const float second_button_y = first_button_y + 36.0f + button_margin;
    const float third_button_y = second_button_y + 36.0f + button_margin;

    if (window == NULL)
        return;
    draw_toolbar_button(window, button_x, first_button_y,
        &(sfColor){0, 0, 255, 220});
    draw_toolbar_button(window, button_x, second_button_y,
        &(sfColor){255, 255, 255, 220});
    draw_toolbar_button(window, button_x, third_button_y,
        &(sfColor){255, 0, 0, 220});
}
