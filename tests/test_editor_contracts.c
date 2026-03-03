/*
** EPITECH PROJECT, 2026
** test_editor_contracts.c
** File description:
** editor API contracts and boundary checks
*/

#include <criterion/criterion.h>
#include "common/command.h"

Test(editor_contracts, window_minimum_size_is_supported)
{
    int code = run_command("timeout 1s ../my_world --width 800 --height 600 > /dev/null 2>&1");

    cr_assert(code == 124 || code == 0,
        "Expected 800x600 support (running loop or clean runtime acceptance)");
}

Test(editor_contracts, window_below_minimum_is_rejected)
{
    int code = run_command("../my_world --width 799 --height 600 > /dev/null 2>&1");

    cr_assert_eq(code, 84, "Expected invalid window size to return FAILURE_EXIT (84)");
}

Test(editor_contracts, legend_save_format_is_supported)
{
    int code = run_command("../my_world --save /tmp/world.legend > /dev/null 2>&1");

    cr_assert_eq(code, 0, "Expected --save to create a .legend map and return success");
    code = run_command("test -f /tmp/world.legend");
    cr_assert_eq(code, 0, "Expected /tmp/world.legend file to be created");
}

Test(editor_contracts, non_legend_save_extension_is_rejected)
{
    int code = run_command("../my_world --save /tmp/world.txt > /dev/null 2>&1");

    cr_assert_eq(code, 84, "Expected non .legend extension to be rejected");
}
