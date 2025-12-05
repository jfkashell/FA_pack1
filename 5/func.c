#include "func.h"

status_code_t logic_remove_digits(FILE *in, FILE *out) {
    int ch;
    while ((ch = fgetc(in)) != EOF) {
        if (!isdigit(ch)) {
            if (fputc(ch, out) == EOF) return STATUS_ERROR_READ_WRITE;
        }
    }
    return STATUS_OK;
}

status_code_t logic_count_letters(FILE *in, FILE *out) {
    int ch;
    unsigned long count = 0;
    
    while ((ch = fgetc(in)) != EOF) {
        if (ch == '\n') {
            if (fprintf(out, "%lu\n", count) < 0) return STATUS_ERROR_READ_WRITE;
            count = 0;
        } else {
            if (isalpha(ch)) {
                count++;
            }
        }
    }
    if (count > 0 || (ftell(in) > 0)) {
         if (fprintf(out, "%lu\n", count) < 0) return STATUS_ERROR_READ_WRITE;
    }
    return STATUS_OK;
}

status_code_t logic_count_special(FILE *in, FILE *out) {
    int ch;
    unsigned long count = 0;
    
    while ((ch = fgetc(in)) != EOF) {
        if (ch == '\n') {
            if (fprintf(out, "%lu\n", count) < 0) return STATUS_ERROR_READ_WRITE;
            count = 0;
        } else {
            if (!isalnum(ch) && ch != ' ') {
                count++;
            }
        }
    }
    if (count > 0) {
        if (fprintf(out, "%lu\n", count) < 0) return STATUS_ERROR_READ_WRITE;
    }
    return STATUS_OK;
}

status_code_t logic_ascii_hex(FILE *in, FILE *out) {
    int ch;
    while ((ch = fgetc(in)) != EOF) {
        if (isdigit(ch)) {
            if (fputc(ch, out) == EOF) return STATUS_ERROR_READ_WRITE;
        } else {
            if (fprintf(out, "%X", (unsigned char)ch) < 0) return STATUS_ERROR_READ_WRITE;
        }
    }
    return STATUS_OK;
}

status_code_t process_file(FILE *in, FILE *out, work_mode_t mode) {
    if (!in || !out) return STATUS_ERROR_INVALID_PARAMETER;

    switch (mode) {
        case MODE_REMOVE_DIGITS: return logic_remove_digits(in, out);
        case MODE_COUNT_LETTERS: return logic_count_letters(in, out);
        case MODE_COUNT_SPECIAL: return logic_count_special(in, out);
        case MODE_ASCII_HEX:     return logic_ascii_hex(in, out);
        default: return STATUS_ERROR_INVALID_PARAMETER;
    }
}

status_code_t generate_output_filename(const char *input_path, char **output_path) {
    if (!input_path || !output_path) return STATUS_ERROR_INVALID_PARAMETER;

    const char *last_slash = strrchr(input_path, '/');
    const char *last_backslash = strrchr(input_path, '\\');
    
    const char *filename_start = input_path;
    
    if (last_slash && last_backslash) {
        filename_start = (last_slash > last_backslash) ? last_slash + 1 : last_backslash + 1;
    } else if (last_slash) {
        filename_start = last_slash + 1;
    } else if (last_backslash) {
        filename_start = last_backslash + 1;
    }

    size_t prefix_len = filename_start - input_path;
    size_t name_len = strlen(filename_start);
    size_t new_len = prefix_len + 4 + name_len + 1;

    *output_path = (char *)malloc(new_len);
    if (*output_path == NULL) return STATUS_ERROR_MEMORY;

    if (prefix_len > 0) {
        strncpy(*output_path, input_path, prefix_len);
    }
    strcpy(*output_path + prefix_len, "out_");
    strcat(*output_path, filename_start);

    return STATUS_OK;
}