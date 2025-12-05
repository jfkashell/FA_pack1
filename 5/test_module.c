#include <assert.h>
#include "func.h"

void create_temp_file(const char *name, const char *content) {
    FILE *f = fopen(name, "w");
    assert(f != NULL);
    fprintf(f, "%s", content);
    fclose(f);
}

void read_file_content(const char *name, char *buffer, size_t size) {
    FILE *f = fopen(name, "r");
    assert(f != NULL);
    size_t read_len = fread(buffer, 1, size - 1, f);
    buffer[read_len] = '\0';
    fclose(f);
}

void run_tests() {
    printf("Running Task 5 tests...\n");

    const char *in_name = "test_in.txt";
    const char *out_name = "test_out.txt";
    char buffer[1024];
    status_code_t st;
    FILE *in, *out;

    create_temp_file(in_name, "abc123def456");
    in = fopen(in_name, "r");
    out = fopen(out_name, "w");
    
    st = process_file(in, out, MODE_REMOVE_DIGITS);
    assert(st == STATUS_OK);
    
    fclose(in);
    fclose(out);
    
    read_file_content(out_name, buffer, sizeof(buffer));
    assert(strcmp(buffer, "abcdef") == 0);
    printf("[PASS] Remove digits\n");

    create_temp_file(in_name, "a1b\nCC\n123"); 
    in = fopen(in_name, "r");
    out = fopen(out_name, "w");
    st = process_file(in, out, MODE_COUNT_LETTERS);
    assert(st == STATUS_OK);
    fclose(in);
    fclose(out);

    read_file_content(out_name, buffer, sizeof(buffer));
    assert(strcmp(buffer, "2\n2\n0\n") == 0);
    printf("[PASS] Count letters\n");

    create_temp_file(in_name, "Hello World\n#$%\n123");
    in = fopen(in_name, "r");
    out = fopen(out_name, "w");
    st = process_file(in, out, MODE_COUNT_SPECIAL);
    assert(st == STATUS_OK);
    fclose(in);
    fclose(out);

    read_file_content(out_name, buffer, sizeof(buffer));
    assert(strcmp(buffer, "0\n3\n0\n") == 0);
    printf("[PASS] Count special\n");

    create_temp_file(in_name, "C");
    in = fopen(in_name, "r");
    out = fopen(out_name, "w");
    process_file(in, out, MODE_ASCII_HEX);
    fclose(in); fclose(out);
    read_file_content(out_name, buffer, sizeof(buffer));
    assert(strcmp(buffer, "43") == 0);
    printf("[PASS] ASCII Hex\n");

    char *gen_name = NULL;
    st = generate_output_filename("input.txt", &gen_name);
    assert(st == STATUS_OK);
    assert(strcmp(gen_name, "out_input.txt") == 0);
    free(gen_name);

    st = generate_output_filename("folder/data.dat", &gen_name);
    assert(st == STATUS_OK);
    assert(strcmp(gen_name, "folder/out_data.dat") == 0);
    free(gen_name);
    
    printf("[PASS] Filename generation\n");

    remove(in_name);
    remove(out_name);

    printf("All tests passed!\n");
}

int main() {
    run_tests();
    return 0;
}