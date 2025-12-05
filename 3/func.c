#include "func.h"

bool double_equals(double a, double b, double epsilon) {
    return fabs(a - b) < epsilon;
}

status_code_t string_to_long(const char *str, long *result) {
    if (!str || !*str) return STATUS_ERROR_INVALID_PARAMETER;
    
    const char *p = str;
    int sign = 1;

    while (isspace((unsigned char)*p)) p++;

    if (*p == '-') {
        sign = -1;
        p++;
    } else if (*p == '+') {
        p++;
    }

    if (!isdigit((unsigned char)*p)) return STATUS_ERROR_INVALID_PARAMETER;

    long acc = 0;
    while (isdigit((unsigned char)*p)) {
        int digit = *p - '0';
        
        if (sign == 1) {
             if (acc > (LONG_MAX - digit) / 10) return STATUS_ERROR_OVERFLOW;
        } else {
             if (-acc < (LONG_MIN + digit) / 10) return STATUS_ERROR_OVERFLOW;
        }

        acc = acc * 10 + digit;
        p++;
    }

    while (*p != '\0') {
        if (!isspace((unsigned char)*p)) return STATUS_ERROR_INVALID_PARAMETER;
        p++;
    }

    *result = acc * sign;
    return STATUS_OK;
}

status_code_t string_to_double(const char *str, double *result) {
    if (!str || !*str) return STATUS_ERROR_INVALID_PARAMETER;
    
    double res = 0.0;
    double sign = 1.0;
    const char *p = str;

    while (isspace((unsigned char)*p)) p++;

    if (*p == '-') {
        sign = -1.0;
        p++;
    } else if (*p == '+') {
        p++;
    }

    if (!isdigit((unsigned char)*p) && *p != '.') return STATUS_ERROR_INVALID_PARAMETER;

    while (isdigit((unsigned char)*p)) {
        res = res * 10.0 + (*p - '0');
        p++;
    }

    if (*p == '.') {
        p++;
        double fraction = 0.1;
        while (isdigit((unsigned char)*p)) {
            res += (*p - '0') * fraction;
            fraction *= 0.1;
            p++;
        }
    }

    while (*p != '\0') {
        if (!isspace((unsigned char)*p)) return STATUS_ERROR_INVALID_PARAMETER;
        p++;
    }

    *result = res * sign;
    return STATUS_OK;
}

status_code_t solve_quadratic(double eps, double a, double b, double c, roots_result_t *result) {
    if (!result) return STATUS_ERROR_INVALID_PARAMETER;
    
    result->count = 0;
    result->infinite_roots = false;

    if (double_equals(a, 0.0, eps)) {
        if (double_equals(b, 0.0, eps)) {
            if (double_equals(c, 0.0, eps)) {
                result->infinite_roots = true;
            }
        } else {
            result->x1 = -c / b;
            result->count = 1;
        }
        return STATUS_OK;
    }

    double d = b * b - 4 * a * c;

    if (d < -eps) {
        result->count = 0;
    } else if (double_equals(d, 0.0, eps)) {
        result->x1 = -b / (2 * a);
        result->count = 1;
    } else {
        double sqrt_d = sqrt(d);
        result->x1 = (-b + sqrt_d) / (2 * a);
        result->x2 = (-b - sqrt_d) / (2 * a);
        result->count = 2;
    }

    return STATUS_OK;
}

status_code_t check_multiple(long a, long b, bool *result) {
    if (result == NULL) return STATUS_ERROR_INVALID_PARAMETER;
    if (a == 0 || b == 0) return STATUS_ERROR_INVALID_PARAMETER;

    *result = (a % b == 0);
    return STATUS_OK;
}

status_code_t check_right_triangle(double eps, double a, double b, double c, bool *result) {
    if (result == NULL) return STATUS_ERROR_INVALID_PARAMETER;
    if (a <= eps || b <= eps || c <= eps) return STATUS_ERROR_INVALID_PARAMETER;

    bool cond1 = double_equals(a * a + b * b, c * c, eps);
    bool cond2 = double_equals(a * a + c * c, b * b, eps);
    bool cond3 = double_equals(b * b + c * c, a * a, eps);

    *result = (cond1 || cond2 || cond3);
    return STATUS_OK;
}