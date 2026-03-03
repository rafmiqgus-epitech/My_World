/*
** EPITECH PROJECT, 2025
** my_printf.h
** File description:
** Header file for my_printf function
*/

#ifndef MY_PRINTF_H_
    #define MY_PRINTF_H_

    #include <stdarg.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include <stdbool.h>
    #include "../result_pattern_design.h"

typedef struct flags {
    bool hash;
    bool zero;
    bool minus;
    bool plus;
    bool space;
} flags_t;

typedef struct spec {
    flags_t flags;
    int width;
    int precision;
    char length[3];
    char specifier;
} spec_t;

struct spec_metrics {
    size_t content_size;
    size_t spec_size;
};

int my_printf(const char *format, ...);
resultSize_t get_output_size(const char *format, va_list args);
spec_t spec_parser(const char *format, va_list args);
int fill_buffer(char *output, const char *format, va_list args, size_t output_size);
size_t get_content_size(spec_t *spec, va_list args);
char *length_handler(spec_t *spec, va_list args, size_t size);
const char *get_flags(const char *format, spec_t *spec);
const char *get_width(const char *format, spec_t *spec, va_list args);
const char *get_precision(const char *format, spec_t *spec, va_list args);
const char *get_length(const char *format, spec_t *spec);
void get_specifier(const char *format, spec_t *spec);
size_t get_spec_size(spec_t *spec);
resultString_t get_specifier_content(spec_t *spec, va_list args, size_t size);
resultString_t get_spec_content(spec_t *spec, va_list args, size_t size);
resultString_t apply_precision(char *content, spec_t *spec);
char *default_length_handler(spec_t *spec, va_list args, size_t size);
char *safe_return(char *str);
char *utoa_base(unsigned long long nb, const char *base);
char *signed_to_str(long long nb);
char *length_handler(spec_t *spec, va_list args, size_t size);
char *h_length_handler(spec_t *spec, va_list args, size_t size);
char *hh_length_handler(spec_t *spec, va_list args, size_t size);
char *l_length_handler(spec_t *spec, va_list args, size_t size);
char *ll_length_handler(spec_t *spec, va_list args, size_t size);
char *l_maj_length_handler(spec_t *spec, va_list args, size_t size);
char *z_length_handler(spec_t *spec, va_list args, size_t size);
char *j_length_handler(spec_t *spec, va_list args, size_t size);

#endif /* MY_PRINTF_H_ */
