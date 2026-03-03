/*
** EPITECH PROJECT, 2025
** l_maj_length_handler.c
** File description:
** handler for L length modifier
*/

#include "../../my.h"
#include "../my_printf.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <string.h>


char *l_maj_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    switch (spec->specifier) {
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
        case 'a':
        case 'A':
            str = my_ftoa(va_arg(args, long double), spec->precision);
            return safe_return(str);
        default:
            return default_length_handler(spec, args, size);
    }
}
