#include "func.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <flag> <input_file> [output_file]\n", argv[0]);
        return STATUS_ERROR_INVALID_PARAMETER;
    }

    const char *flag_str = argv[1];
    const char *input_path = argv[2];
    char *output_path = NULL;
    bool custom_output_allocated = false;

    if ((flag_str[0] != '-' && flag_str[0] != '/') || strlen(flag_str) < 2) {
        printf("Error: Invalid flag format\n");
        return STATUS_ERROR_INVALID_PARAMETER;
    }

    work_mode_t mode;
    bool custom_name_flag = false;
    char option_char;

    if (flag_str[1] == 'n') {
        custom_name_flag = true;
        if (strlen(flag_str) < 3) {
            printf("Error: Missing option char after 'n'\n");
            return STATUS_ERROR_INVALID_PARAMETER;
        }
        option_char = flag_str[2];
    } else {
        option_char = flag_str[1];
    }

    switch (option_char) {
        case 'd': mode = MODE_REMOVE_DIGITS; break;
        case 'i': mode = MODE_COUNT_LETTERS; break;
        case 's': mode = MODE_COUNT_SPECIAL; break;
        case 'a': mode = MODE_ASCII_HEX; break;
        default:
            printf("Error: Unknown option '%c'\n", option_char);
            return STATUS_ERROR_INVALID_PARAMETER;
    }

    if (custom_name_flag) {
        if (argc != 4) {
            printf("Error: Custom output filename required as 3rd argument\n");
            return STATUS_ERROR_INVALID_PARAMETER;
        }
        output_path = argv[3]; 
    } else {
        status_code_t st = generate_output_filename(input_path, &output_path);
        if (st != STATUS_OK) {
            printf("Error: Memory allocation failed\n");
            return st;
        }
        custom_output_allocated = true;
    }

    FILE *in = fopen(input_path, "r");
    if (!in) {
        printf("Error: Cannot open input file '%s'\n", input_path);
        if (custom_output_allocated) free(output_path);
        return STATUS_ERROR_FILE_OPEN;
    }

    FILE *out = fopen(output_path, "w");
    if (!out) {
        printf("Error: Cannot open output file '%s'\n", output_path);
        fclose(in);
        if (custom_output_allocated) free(output_path);
        return STATUS_ERROR_FILE_OPEN;
    }

    status_code_t status = process_file(in, out, mode);

    fclose(in);
    fclose(out);

    if (status != STATUS_OK) {
        printf("Error: File processing failed (code %d)\n", status);
    } else {
        printf("Success. Output written to '%s'\n", output_path);
    }

    if (custom_output_allocated) {
        free(output_path);
    }

    return status;
}