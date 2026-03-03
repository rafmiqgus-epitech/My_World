/*
** EPITECH PROJECT, 2025
** fill_buffer.c
** File description:
** fills the ouputted buffer
*/

#include <stddef.h>
#include <stdarg.h>
#include "../../my.h"
#include "../my_printf.h"
#include "../../result_pattern_design.h"

static resultString_t spec_handler(const char *format, size_t *size,
    va_list args, size_t *i)
{
    const char *format_tmp = format;
    spec_t spec = spec_parser(&format_tmp[*i], args);
    resultString_t spec_content;

    if (!spec.specifier)
        return OkString("");
    spec_content = get_spec_content(&spec, args, *size);
    if (spec_content.ok == false)
        return ErrString("Something went wrong while getting spec content");
    *i += my_strlen(spec_content.data.string) - 1;
    return spec_content;
}

int fill_buffer(char *output, const char *format, va_list args, size_t size)
{
    resultString_t spec_content;

    for (size_t i = 0; format[i]; i++) {
        if (format[i] != '%') {
            output[i] = format[i];
            continue;
        }
        spec_content = spec_handler(format, &size, args, &i);
        if (spec_content.ok == false) {
            print_error("Something went wrong while filling the buffer\n");
            return 84;
        }
        if (spec_content.data.string == NULL)
            output[i] = format[i];
            continue;
        my_strcat(output, spec_content.data.string);
    }
    output[size] = '\0';
    return 0;
}
