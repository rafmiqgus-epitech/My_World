/*
** EPITECH PROJECT, 2026
** buttons.c
** File description:
** render toolbar buttons
*/

#include "button.h"
#include "render.h"

#include <SFML/Graphics/Color.h>
#include <SFML/Graphics/Font.h>
#include <SFML/Graphics/RectangleShape.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Text.h>
#include <SFML/System/Vector2.h>
#include <stdio.h>

static const toolbar_button_t TOOLBAR_BUTTONS[BUTTON_ACTION_COUNT] = {
    {
        .action = BUTTON_ACTION_RAISE,
        .bounds = {16.0f, 12.0f, 120.0f, 36.0f},
        .color = {76, 175, 80, 220}
    },
    {
        .action = BUTTON_ACTION_LOWER,
        .bounds = {16.0f, 56.0f, 120.0f, 36.0f},
        .color = {244, 67, 54, 220}
    },
    {
        .action = BUTTON_ACTION_RESET_MAP,
        .bounds = {16.0f, 100.0f, 120.0f, 36.0f},
        .color = {255, 255, 255, 220}
    },
    {
        .action = BUTTON_ACTION_MAP_SIZE,
        .bounds = {16.0f, 144.0f, 120.0f, 36.0f},
        .color = {255, 193, 7, 220}
    }
};

const toolbar_button_t *get_toolbar_buttons(size_t *count)
{
    if (count != NULL)
        *count = BUTTON_ACTION_COUNT;
    return TOOLBAR_BUTTONS;
}

bool get_clicked_toolbar_button(const sfVector2f *click,
    button_action_t *action)
{
    size_t count;
    const toolbar_button_t *buttons = get_toolbar_buttons(&count);

    if (click == NULL || action == NULL)
        return false;
    for (size_t i = 0; i < count; ++i) {
        if (!sfFloatRect_contains(&buttons[i].bounds, click->x, click->y))
            continue;
        *action = buttons[i].action;
        return true;
    }
    return false;
}

static void draw_toolbar_button(sfRenderWindow *window,
    const toolbar_button_t *toolbar_button, bool is_active)
{
    sfRectangleShape *shape = sfRectangleShape_create();
    sfColor outline = {20, 20, 20, 255};

    if (toolbar_button == NULL || window == NULL)
        return;
    sfRectangleShape_setSize(shape, (sfVector2f){
            toolbar_button->bounds.width, toolbar_button->bounds.height});
    sfRectangleShape_setPosition(shape, (sfVector2f){
            toolbar_button->bounds.left, toolbar_button->bounds.top});
    sfRectangleShape_setFillColor(shape, toolbar_button->color);
    sfRectangleShape_setOutlineColor(shape, outline);
    sfRectangleShape_setOutlineThickness(shape, is_active ? 4.0f : 2.0f);
    sfRenderWindow_drawRectangleShape(window, shape, NULL);
    sfRectangleShape_destroy(shape);
}

static bool build_button_label(char label[32], button_action_t action,
    const map_t *map)
{
    if (label == NULL)
        return false;
    if (action == BUTTON_ACTION_RAISE)
        return snprintf(label, 32, "Raise") > 0;
    if (action == BUTTON_ACTION_LOWER)
        return snprintf(label, 32, "Lower") > 0;
    if (action == BUTTON_ACTION_RESET_MAP)
        return snprintf(label, 32, "Reset") > 0;
    return snprintf(label, 32, "%ux%u", map->width, map->height) > 0;
}

static void draw_button_label(sfRenderWindow *window,
    const toolbar_button_t *button, const sfFont *font, const char *label)
{
    sfText *text = sfText_create();
    sfFloatRect bounds;

    if (text == NULL || font == NULL || label == NULL)
        return;
    sfText_setFont(text, font);
    sfText_setCharacterSize(text, 16);
    sfText_setString(text, label);
    sfText_setFillColor(text, sfBlack);
    bounds = sfText_getLocalBounds(text);
    sfText_setOrigin(text, (sfVector2f){
            bounds.width / 2.0f, bounds.height / 2.0f});
    sfText_setPosition(text, (sfVector2f){
            button->bounds.left + (button->bounds.width / 2.0f),
            button->bounds.top + (button->bounds.height / 2.0f) - 4.0f});
    sfRenderWindow_drawText(window, text, NULL);
    sfText_destroy(text);
}

void toolbar_render(editor_t *editor)
{
    char label[32];
    size_t count;
    const toolbar_button_t *buttons = get_toolbar_buttons(&count);
    const sfFont *font = editor->assets.ui_font;

    if (editor == NULL || editor->window == NULL)
        return;
    for (size_t i = 0; i < count; ++i) {
        if (!build_button_label(label, buttons[i].action, &editor->map))
            continue;
        draw_toolbar_button(editor->window, &buttons[i],
            buttons[i].action == editor->active_button);
        draw_button_label(editor->window, &buttons[i], font, label);
    }
}
