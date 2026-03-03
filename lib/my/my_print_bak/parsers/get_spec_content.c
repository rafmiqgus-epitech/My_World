/*
** EPITECH PROJECT, 2025
** get_spec_content.c
** File description:
** functions to get the the size of the content of a given spec
*/

#include "../my_printf.h"
#include "../../result_pattern_design.h"
#include <stdarg.h>

resultString_t get_spec_content(spec_t *spec, va_list args, size_t size)
{
    resultString_t raw_content = get_specifier_content(spec, args, size);
    resultString_t spec_content;

    if (raw_content.ok == false)
        return ErrString("Something went wrong while getting spec content");
    spec_content = apply_precision(spec, raw_content.data.string);
    if (spec_content.ok == false)
        return ErrString("Something went wrong while applying precision");
    return OkString(spec_content.data.string);
}
