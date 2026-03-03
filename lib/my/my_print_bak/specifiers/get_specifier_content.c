/*
** EPITECH PROJECT, 2025
** get_specifier_content.c
** File description:
** functions to get the content of a specifier based on a spec_t and a va_list
*/

#include "../my_printf.h"
#include "../../result_pattern_design.h"
#include "../../my.h"
#include <stdarg.h>

static resultString_t pointer_handler(void *ptr)
{
    unsigned long addr = (unsigned long)ptr;
    char *hex_addr = my_int_to_base(addr, "0123456789abcdef");
    char *ptr_str;

    if (!hex_addr) {
        return ErrString("Something went wrong while converting pointer to \
            string when handling pointer specifier");
    }
    ptr_str = my_strcat("0x", hex_addr);
    free(hex_addr);
    return OkString(ptr_str);
}

resultString_t default_case_handler(spec_t *spec, va_list args, size_t size)
{
    char *content = length_handler(spec, args, size);

    return OkString(content);
}

resultString_t get_specifier_content(spec_t *spec, va_list args, size_t size)
{
    resultString_t str_ptr;

    switch (spec->specifier) {
        case '%':
            return OkString("%");
        case 's':
            return OkString(va_arg(args, char *));
        case 'p':
            str_ptr = pointer_handler(va_arg(args, void *));
            if (str_ptr.ok == false) {
                return ErrString("Something went wrong while handling pointer specifier");
            } else {
                return str_ptr;
            }
        default:
            return default_case_handler(spec, args, size);
    }
}
