#include "func.h"

status_code_t string_to_double(const char *str, double *result) {
    if (!str || !*str) return STATUS_ERROR_INVALID_PARAMETER;
    char *endptr = NULL;
    *result = strtod(str, &endptr);
    if (str == endptr || *endptr != '\0') return STATUS_ERROR_INVALID_PARAMETER;
    return STATUS_OK;
}

double func_a(double x) {
    if (fabs(x) < 1e-7) return 1.0;
    return log(1.0 + x) / x;
}

double func_b(double x) {
    return exp(-(x * x) / 2.0);
}

double func_c(double x) {
    if (x > 1.0 - 1e-7) x = 1.0 - 1e-7; 
    return log(1.0 / (1.0 - x));
}

double func_d(double x) {
    if (fabs(x) < 1e-7) return 1.0;
    return pow(x, x);
}

double trapezoidal_step(math_func_t f, double a, double b, int n) {
    double h = (b - a) / n;
    double sum = (f(a) + f(b)) / 2.0;
    
    for (int i = 1; i < n; i++) {
        sum += f(a + i * h);
    }
    
    return sum * h;
}

status_code_t calculate_integral(double eps, math_func_t f, double *result) {
    if (eps <= 0 || eps >= 1) return STATUS_ERROR_INVALID_PARAMETER;
    if (!f || !result) return STATUS_ERROR_INVALID_PARAMETER;

    double a = 0.0;
    double b = 1.0;
    
    int n = 4;
    double current_val = trapezoidal_step(f, a, b, n);
    double prev_val;

    do {
        prev_val = current_val;
        n *= 2;
        current_val = trapezoidal_step(f, a, b, n);
        
        if (n > 100000000) return STATUS_ERROR_CONVERGENCE;

    } while (fabs(current_val - prev_val) / 3.0 > eps);

    *result = current_val;
    return STATUS_OK;
}