#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include <limits.h>

typedef enum {
    STATUS_OK,
    STATUS_ERROR_INVALID_PARAMETER,
    STATUS_ERROR_INVALID_FLAG,
    STATUS_ERROR_MISSING_ARGS,
    STATUS_ERROR_OVERFLOW
} status_code_t;

typedef struct {
    double x1;
    double x2;
    int count;
    bool infinite_roots;
} roots_result_t;

status_code_t string_to_long(const char *str, long *result);
status_code_t string_to_double(const char *str, double *result);

bool double_equals(double a, double b, double epsilon);
status_code_t solve_quadratic(double eps, double a, double b, double c, roots_result_t *result);
status_code_t check_multiple(long a, long b, bool *result);
status_code_t check_right_triangle(double eps, double a, double b, double c, bool *result);

#endif