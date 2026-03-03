/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** contains the function necessary to get the final size of the format
*/

#include "../../my.h"
#include "../my_printf.h"
#include "../../result_pattern_design.h"

static resultSize_t spec_handler(const char *format, size_t *size,
    va_list args, size_t *i)
{
    const char *format_tmp = format;
    struct spec_metrics spec_sizes;
    spec_t spec = spec_parser(&format_tmp[*i], args);
    resultString_t spec_content;

    if (!spec.specifier)
        return OkSize(0);
    spec_content = get_spec_content(&spec, args, *size);
    if (spec_content.ok == false)
        return ErrSize("Something went wrong while getting spec content");
    spec_sizes.content_size = my_strlen(spec_content.data.string);
    spec_sizes.spec_size = get_spec_size(&spec);
    *i += spec_sizes.spec_size - 1;
    return OkSize(spec_sizes.spec_size);
}

resultSize_t get_output_size(const char *format, va_list args)
{
    resultSize_t size;
    resultSize_t size_tmp;

    if (my_strlen(format) == 0)
        return OkSize(0);
    for (size_t i = 0; format[i]; i++) {
        if (format[i] != '%') {
            size.data.size++;
            continue;
        }
        size_tmp = spec_handler(format, &size.data.size, args, &i);
        if (size_tmp.ok == false)
            return ErrSize("Something went wrong while getting spec content");
        if (size_tmp.data.size == 0) {
            size.data.size++;
            continue;
        }
        size.data.size += size_tmp.data.size;
    }
    return size;
}
