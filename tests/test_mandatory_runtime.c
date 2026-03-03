/*
** EPITECH PROJECT, 2026
** test_mandatory_runtime.c
** File description:
** mandatory runtime behavior tests
*/

#include <criterion/criterion.h>
#include "common/command.h"

Test(mandatory_runtime, binary_is_produced_by_root_build)
{
    int code = run_command("test -x ../my_world");

    cr_assert_eq(code, 0, "Expected ../my_world executable after root build");
}

Test(mandatory_runtime, event_loop_does_not_exit_immediately)
{
    int code = run_command("timeout 1s ../my_world > /dev/null 2>&1");

    cr_assert_eq(code, 124,
        "Expected an active frame loop waiting for events (timeout code 124)");
}

Test(mandatory_runtime, keyboard_shortcut_allows_clean_exit)
{
    int code = run_command("printf 'q' | timeout 1s ../my_world > /dev/null 2>&1");

    cr_assert_eq(code, 0,
        "Expected keyboard input to be handled and process to exit cleanly");
}
