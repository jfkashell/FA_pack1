#include "func.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("To use: %s <epsilon>\n", argv[0]);
        return STATUS_ERROR_INVALID_PARAMETER;
    }

    double eps;
    status_code_t st = string_to_double(argv[1], &eps);
    if (st != STATUS_OK || eps <= 0 || eps >= 1) {
        printf("Error: Invalid epsilon (must be > 0 and < 1)\n");
        return STATUS_ERROR_INVALID_PARAMETER;
    }

    double result;
    status_code_t status;

    printf("Calculating integrals with epsilon = %e\n", eps);

    status = calculate_integral(eps, func_a, &result);
    if (status == STATUS_OK) printf("a) Integral ln(1+x)/x:  %.8f\n", result);
    else printf("a) Error calculating integral\n");

    status = calculate_integral(eps, func_b, &result);
    if (status == STATUS_OK) printf("b) Integral e^(-x^2/2): %.8f\n", result);
    else printf("b) Error calculating integral\n");

    status = calculate_integral(eps, func_c, &result);
    if (status == STATUS_OK) printf("c) Integral ln(1/(1-x)): %.8f\n", result);
    else printf("c) Error calculating integral\n");

    status = calculate_integral(eps, func_d, &result);
    if (status == STATUS_OK) printf("d) Integral x^x:        %.8f\n", result);
    else printf("d) Error calculating integral\n");

    return STATUS_OK;
}