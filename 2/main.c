#include "func.h"

int main() {
    char buffer[256];
    unsigned int t_count = 0;
    status_code_t status;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return STATUS_ERROR_EMPTY_INPUT;
    }

    status = parse_uint(buffer, &t_count);
    if (status != STATUS_OK || t_count == 0) {
        return status;
    }

    unsigned int *queries = (unsigned int *)malloc(t_count * sizeof(unsigned int));
    if (queries == NULL) {
        return STATUS_ERROR_MEMORY;
    }
    
    for (unsigned int i = 0; i < t_count; ++i) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            free(queries);
            return STATUS_ERROR_INVALID_INPUT;
        }
        
        status = parse_uint(buffer, &queries[i]);
        if (status != STATUS_OK || queries[i] == 0) {
            free(queries);
            return status;
        }
    }

    for (unsigned int i = 0; i < t_count; ++i) {
        unsigned int result_prime;
        status = get_nth_prime(queries[i], &result_prime);
        
        if (status == STATUS_OK) {
            printf("%u\n", result_prime);
        }
    }

    free(queries);
    return STATUS_OK;
}