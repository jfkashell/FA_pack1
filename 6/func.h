#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>

typedef enum {
    STATUS_OK,
    STATUS_ERROR_INVALID_PARAMETER,
    STATUS_ERROR_CONVERGENCE
} status_code_t;

status_code_t string_to_double(const char *str, double *result);

typedef double (*math_func_t)(double);

status_code_t calculate_integral(double eps, math_func_t f, double *result);

double func_a(double x);
double func_b(double x);
double func_c(double x);
double func_d(double x);

#endif