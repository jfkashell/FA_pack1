#include "func.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("To run: %s <number> <flag>\n", argv[0]);
        return STATUS_ERROR_INVALID_INPUT;
    }

    long long x;
    if (string_to_long(argv[1], &x) != STATUS_OK) {
        printf("Error: Invalid number format\n");
        return STATUS_ERROR_INVALID_INPUT;
    }

    const char *flag_str = argv[2];
    if ((flag_str[0] != '-' && flag_str[0] != '/') || strlen(flag_str) != 2) {
        printf("Error: Invalid flag format\n");
        return STATUS_ERROR_INVALID_INPUT;
    }

    char flag = flag_str[1];
    status_code_t status = STATUS_OK;

    switch (flag) {
        case 'h':
            status = task_h(x);
            if (status == STATUS_ERROR_NO_RESULT) {
                printf("No multiples found\n");
            }
            break;
        case 'p': {
            bool result;
            status = task_p(x, &result);
            if (status == STATUS_OK) {
                printf(result ? "Prime\n" : "Composite\n");
            }
            break;
        }
        case 's':
            status = task_s(x);
            break;
        case 'e':
            status = task_e(x);
            break;
        case 'a': {
            long long sum;
            status = task_a(x, &sum);
            if (status == STATUS_OK) {
                printf("%lld\n", sum);
            }
            break;
        }
        case 'f': {
            unsigned long long fact;
            status = task_f(x, &fact);
            if (status == STATUS_OK) {
                printf("%llu\n", fact);
            }
            break;
        }
        default:
            printf("Error: Unknown flag\n");
            return STATUS_ERROR_INVALID_INPUT;
    }

    if (status == STATUS_ERROR_INVALID_INPUT) {
        printf("Error: Invalid input\n");
    } else if (status == STATUS_ERROR_OVERFLOW) {
        printf("Error: Overflow\n");
    }

    return (status == STATUS_ERROR_NO_RESULT) ? STATUS_OK : status;
}