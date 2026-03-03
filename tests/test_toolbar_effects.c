/*
** EPITECH PROJECT, 2026
** test_toolbar_effects.c
** File description:
** toolbar and terrain effects tests
*/

#include <criterion/criterion.h>
#include "common/command.h"

Test(toolbar_effects, altitude_effect_symbol_is_exported)
{
    int code = run_command("nm -g ../my_world | grep -Eq '(raise|lower|set)_tile_altitude'");

    cr_assert_eq(code, 0,
        "Expected altitude modification function symbol to exist");
}

Test(toolbar_effects, reset_altitude_effect_symbol_is_exported)
{
    int code = run_command("nm -g ../my_world | grep -Eq 'reset_(map|tile)_altitudes'");

    cr_assert_eq(code, 0,
        "Expected altitude reset effect symbol to exist");
}

Test(toolbar_effects, area_of_effect_resize_symbol_is_exported)
{
    int code = run_command("nm -g ../my_world | grep -Eq '(set|change)_effect_radius'");

    cr_assert_eq(code, 0,
        "Expected area-of-effect size function symbol to exist");
}

Test(toolbar_effects, toolbar_state_symbol_is_exported)
{
    int code = run_command("nm -g ../my_world | grep -Eq '(toolbar|tool)_select_(effect|mode)'");

    cr_assert_eq(code, 0,
        "Expected toolbar effect selection symbol to exist");
}
