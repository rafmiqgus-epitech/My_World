/*
** EPITECH PROJECT, 2026
** test_projection_texture_selection.c
** File description:
** projection, texture and tile selection tests
*/

#include <criterion/criterion.h>
#include "common/command.h"

Test(projection_and_render, projection_symbol_is_exported)
{
    int code = run_command("nm -g ../my_world | grep -Eq 'world_project_(iso|parallel|3d)'");

    cr_assert_eq(code, 0,
        "Expected one projection function symbol: world_project_iso/parallel/3d");
}

Test(projection_and_render, textured_tile_renderer_symbol_is_exported)
{
    int code = run_command("nm -g ../my_world | grep -Eq 'render_(textured_)?tile'");

    cr_assert_eq(code, 0,
        "Expected textured tile rendering symbol to be present");
}

Test(projection_and_render, mouse_tile_selection_symbol_is_exported)
{
    int code = run_command("nm -g ../my_world | grep -Eq '(pick|select)_tile(_at)?' ");

    cr_assert_eq(code, 0,
        "Expected mouse tile selection symbol to be present");
}
