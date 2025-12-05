#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include <float.h>

typedef enum {
    STATUS_OK,
    STATUS_ERROR_INVALID_PARAMETER,
    STATUS_ERROR_CONVERGENCE
} status_code_t;

status_code_t string_to_double(const char *str, double *result);

status_code_t calc_e_limit(double eps, double *res);
status_code_t calc_e_series(double eps, double *res);
status_code_t calc_e_equation(double eps, double *res);

status_code_t calc_pi_limit(double eps, double *res);
status_code_t calc_pi_series(double eps, double *res);
status_code_t calc_pi_equation(double eps, double *res);

status_code_t calc_ln2_limit(double eps, double *res);
status_code_t calc_ln2_series(double eps, double *res);
status_code_t calc_ln2_equation(double eps, double *res);

status_code_t calc_sqrt2_limit(double eps, double *res);
status_code_t calc_sqrt2_product(double eps, double *res);
status_code_t calc_sqrt2_equation(double eps, double *res);

status_code_t calc_gamma_limit(double eps, double *res);
status_code_t calc_gamma_series(double eps, double *res);
status_code_t calc_gamma_equation(double eps, double *res);

#endif