/*
** EPITECH PROJECT, 2025
** get_spec_size.c
** File description:
** compute the size (number of characters) of a parsed specifier
*/

#include "../my_printf.h"
#include "../../my.h"
#include <stddef.h>

size_t get_spec_size(spec_t *spec)
{
    size_t size = 0;
    char *int_str = NULL;

    if (spec->flags.hash) size++;
    if (spec->flags.zero) size++;
    if (spec->flags.minus) size++;
    if (spec->flags.plus) size++;
    if (spec->flags.space) size++;
    if (spec->width > 0) {
        int_str = my_itoa(spec->width);
        if (!int_str)
            return 0;
        size += my_strlen(int_str);
    }
    if (spec->precision >= 0) {
        size += 1;
        int_str = my_itoa(spec->precision);
        if (!int_str)
            return 0;
            size += my_strlen(int_str);
            free(int_str);
            int_str = NULL;
    }
    for (int i = 0; i < 3 && spec->length[i]; i++)
        size++;
    if (spec->specifier)
        size++;
    return size;
}
