#include "func.h"

void print_quadratic_solution(double a, double b, double c, roots_result_t res) {
    printf("Equation %.2fx^2 + %.2fx + %.2f = 0: ", a, b, c);
    if (res.infinite_roots) {
        printf("Infinite solutions\n");
    } else if (res.count == 0) {
        printf("No real solutions\n");
    } else if (res.count == 1) {
        printf("x = %.5f\n", res.x1);
    } else {
        printf("x1 = %.5f, x2 = %.5f\n", res.x1, res.x2);
    }
}

bool is_duplicate(double history[][3], int history_count, double a, double b, double c, double eps) {
    for (int i = 0; i < history_count; i++) {
        if (double_equals(history[i][0], a, eps) &&
            double_equals(history[i][1], b, eps) &&
            double_equals(history[i][2], c, eps)) {
            return true;
        }
    }
    return false;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("To use: %s <flag> <params...>\n", argv[0]);
        return STATUS_ERROR_MISSING_ARGS;
    }

    const char *flag_str = argv[1];
    if ((flag_str[0] != '-' && flag_str[0] != '/') || flag_str[2] != '\0') {
        printf("Error: Invalid flag format\n");
        return STATUS_ERROR_INVALID_FLAG;
    }

    char flag = flag_str[1];
    status_code_t status = STATUS_OK;

    switch (flag) {
        case 'q': {
            if (argc != 6) {
                printf("Error: Flag -q requires 4 parameters: epsilon, a, b, c\n");
                return STATUS_ERROR_MISSING_ARGS;
            }

            double eps, coeffs[3];
            if (string_to_double(argv[2], &eps) != STATUS_OK ||
                string_to_double(argv[3], &coeffs[0]) != STATUS_OK ||
                string_to_double(argv[4], &coeffs[1]) != STATUS_OK ||
                string_to_double(argv[5], &coeffs[2]) != STATUS_OK) {
                printf("Error: Invalid number format\n");
                return STATUS_ERROR_INVALID_PARAMETER;
            }

            int perms[6][3] = {
                {0, 1, 2}, {0, 2, 1}, {1, 0, 2},
                {1, 2, 0}, {2, 0, 1}, {2, 1, 0}
            };

            double history[6][3];
            int history_count = 0;

            for (int i = 0; i < 6; i++) {
                double a = coeffs[perms[i][0]];
                double b = coeffs[perms[i][1]];
                double c = coeffs[perms[i][2]];

                if (is_duplicate(history, history_count, a, b, c, eps)) {
                    continue;
                }

                history[history_count][0] = a;
                history[history_count][1] = b;
                history[history_count][2] = c;
                history_count++;

                roots_result_t res;
                solve_quadratic(eps, a, b, c, &res);
                print_quadratic_solution(a, b, c, res);
            }
            break;
        }

        case 'm': {
            if (argc != 4) {
                printf("Error: Flag -m requires 2 integer parameters\n");
                return STATUS_ERROR_MISSING_ARGS;
            }

            long a, b;
            if (string_to_long(argv[2], &a) != STATUS_OK ||
                string_to_long(argv[3], &b) != STATUS_OK) {
                printf("Error: Invalid integer format\n");
                return STATUS_ERROR_INVALID_PARAMETER;
            }

            if (a == 0 || b == 0) {
                 printf("Error: Numbers must be non-zero\n");
                 return STATUS_ERROR_INVALID_PARAMETER;
            }

            bool is_mult;
            status = check_multiple(a, b, &is_mult);
            if (status == STATUS_OK) {
                if (is_mult) printf("Yes, %ld is a multiple of %ld\n", a, b);
                else printf("No, %ld is not a multiple of %ld\n", a, b);
            }
            break;
        }

        case 't': {
            if (argc != 6) {
                printf("Error: Flag -t requires 4 parameters: epsilon, a, b, c\n");
                return STATUS_ERROR_MISSING_ARGS;
            }

            double eps, a, b, c;
            if (string_to_double(argv[2], &eps) != STATUS_OK ||
                string_to_double(argv[3], &a) != STATUS_OK ||
                string_to_double(argv[4], &b) != STATUS_OK ||
                string_to_double(argv[5], &c) != STATUS_OK) {
                printf("Error: Invalid number format\n");
                return STATUS_ERROR_INVALID_PARAMETER;
            }

            bool is_right;
            status = check_right_triangle(eps, a, b, c, &is_right);
            
            if (status == STATUS_ERROR_INVALID_PARAMETER) {
                printf("Error: sides must be > 0\n");
            } else if (status == STATUS_OK) {
                printf(is_right ? "Yes, this is a right triangle\n" : "No, not a right triangle\n");
            }
            break;
        }

        default:
            printf("Error: Unknown flag '%c'\n", flag);
            return STATUS_ERROR_INVALID_FLAG;
    }

    return status;
}