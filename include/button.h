/*
** EPITECH PROJECT, 2026
** button.h
** File description:
** toolbar button definitions
*/

#ifndef BUTTON_H_
    #define BUTTON_H_

    #include <SFML/Graphics.h>
    #include <stdbool.h>
    #include <stddef.h>

typedef enum button_action_e {
    BUTTON_ACTION_RAISE,
    BUTTON_ACTION_LOWER,
    BUTTON_ACTION_RESET_MAP,
    BUTTON_ACTION_MAP_SIZE,
    BUTTON_ACTION_COUNT
} button_action_t;

typedef struct toolbar_button_s {
    button_action_t action;
    sfFloatRect bounds;
    sfColor color;
} toolbar_button_t;

const toolbar_button_t *get_toolbar_buttons(size_t *count);
bool get_clicked_toolbar_button(const sfVector2f *click,
    button_action_t *action);

#endif /* !BUTTON_H_ */
