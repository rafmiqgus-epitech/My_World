/*
** EPITECH PROJECT, 2025
** default_length_handler.c
** File description:
** handler for default length modifier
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


char *default_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    switch (spec->specifier) {
        case 'd':
        case 'i':
            str = signed_to_str(va_arg(args, int));
            return safe_return(str);
        case 'o':
            str = utoa_base(va_arg(args, unsigned int), "01234567");
            return safe_return(str);
        case 'u':
            str = utoa_base(va_arg(args, unsigned int), "0123456789");
            return safe_return(str);
        case 'x':
            str = utoa_base(va_arg(args, unsigned int), "0123456789abcdef");
            return safe_return(str);
        case 'X':
            str = utoa_base(va_arg(args, unsigned int), "0123456789ABCDEF");
            return safe_return(str);
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
        case 'a':
        case 'A':
            str = my_ftoa(
                va_arg(args,
                    double), (spec->precision ? spec->precision : 6));
            return safe_return(str);
        default:
            return NULL;
    }
}
