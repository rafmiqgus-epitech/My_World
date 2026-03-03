/*
** EPITECH PROJECT, 2026
** command.c
** File description:
** test command helper implementation
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <sys/wait.h>

int run_command(const char *cmd)
{
    int status = system(cmd);

    cr_assert_neq(status, -1, "system() failed for command: %s", cmd);
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    if (WIFSIGNALED(status))
        return 128 + WTERMSIG(status);
    return status;
}
