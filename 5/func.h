#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef enum {
    STATUS_OK,
    STATUS_ERROR_INVALID_PARAMETER,
    STATUS_ERROR_FILE_OPEN,
    STATUS_ERROR_MEMORY,
    STATUS_ERROR_READ_WRITE
} status_code_t;

typedef enum {
    MODE_REMOVE_DIGITS,
    MODE_COUNT_LETTERS,
    MODE_COUNT_SPECIAL,
    MODE_ASCII_HEX
} work_mode_t;

status_code_t process_file(FILE *in, FILE *out, work_mode_t mode);
status_code_t generate_output_filename(const char *input_path, char **output_path);

#endif