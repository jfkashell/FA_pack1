#include "func.h"

status_code_t string_to_double(const char *str, double *result) {
    if (!str || !*str) return STATUS_ERROR_INVALID_PARAMETER;
    char *endptr = NULL;
    *result = strtod(str, &endptr);
    if (str == endptr || *endptr != '\0') return STATUS_ERROR_INVALID_PARAMETER;
    return STATUS_OK;
}

status_code_t solve_dichotomy(double (*func)(double), double a, double b, double eps, double *res) {
    if (func(a) * func(b) > 0) return STATUS_ERROR_INVALID_PARAMETER;
    double mid = a;
    while ((b - a) > eps) {
        mid = (a + b) / 2.0;
        if (func(mid) == 0.0) break;
        if (func(a) * func(mid) < 0) b = mid;
        else a = mid;
    }
    *res = (a + b) / 2.0;
    return STATUS_OK;
}

bool is_prime(int n) {
    if (n <= 1) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

status_code_t calc_e_limit(double eps, double *res) {
    double prev = 0.0;
    double current = 2.0;
    long n = 1;
    while (fabs(current - prev) > eps && n < 100000000) {
        prev = current;
        n *= 2;
        current = pow(1.0 + 1.0 / (double)n, n);
    }
    *res = current;
    return STATUS_OK;
}

status_code_t calc_e_series(double eps, double *res) {
    double sum = 1.0;
    double term = 1.0;
    int n = 1;
    while (term > eps) {
        term /= n;
        sum += term;
        n++;
    }
    *res = sum;
    return STATUS_OK;
}

double func_ln_x_minus_1(double x) { return log(x) - 1.0; }
status_code_t calc_e_equation(double eps, double *res) {
    return solve_dichotomy(func_ln_x_minus_1, 2.0, 3.0, eps, res);
}

status_code_t calc_pi_limit(double eps, double *res) {
    double current = 4.0;
    double prev = 0.0;
    int n = 1;
    while (fabs(current - prev) > eps) {
        prev = current;
        n++;
        if (n > 150) break;
        double ln_val = 4.0*n*log(2.0) + 4.0*lgamma(n+1.0) - log((double)n) - 2.0*lgamma(2.0*n+1.0);
        current = exp(ln_val);
    }
    *res = current;
    return STATUS_OK;
}

status_code_t calc_pi_series(double eps, double *res) {
    double sum = 0.0;
    double term;
    int n = 1;
    do {
        term = 4.0 / (2.0 * n - 1.0);
        if (n % 2 == 0) sum -= term;
        else sum += term;
        n++;
    } while (fabs(term) > eps);
    *res = sum;
    return STATUS_OK;
}

double func_cos_plus_1(double x) { return cos(x) + 1.0; }
status_code_t calc_pi_equation(double eps, double *res) {
    return solve_dichotomy(func_cos_plus_1, 3.0, 3.5, eps, res);
}

status_code_t calc_ln2_limit(double eps, double *res) {
    double prev = 0.0;
    double current = 0.0;
    double n = 1.0;
    do {
        prev = current;
        n *= 2.0;
        current = n * (pow(2.0, 1.0/n) - 1.0);
    } while (fabs(current - prev) > eps);
    *res = current;
    return STATUS_OK;
}

status_code_t calc_ln2_series(double eps, double *res) {
    double sum = 0.0;
    double term;
    int n = 1;
    do {
        term = 1.0 / n;
        if (n % 2 == 0) sum -= term;
        else sum += term;
        n++;
    } while (fabs(term) > eps);
    *res = sum;
    return STATUS_OK;
}

double func_exp_minus_2(double x) { return exp(x) - 2.0; }
status_code_t calc_ln2_equation(double eps, double *res) {
    return solve_dichotomy(func_exp_minus_2, 0.0, 1.0, eps, res);
}

status_code_t calc_sqrt2_limit(double eps, double *res) {
    double x = -0.5;
    double prev;
    do {
        prev = x;
        x = prev - (prev * prev) / 2.0 + 1.0;
    } while (fabs(x - prev) > eps);
    *res = x;
    return STATUS_OK;
}

status_code_t calc_sqrt2_product(double eps, double *res) {
    double prod = 1.0;
    double term;
    double k = 2.0;
    double prev_prod;
    do {
        prev_prod = prod;
        term = pow(2.0, pow(2.0, -k));
        prod *= term;
        k += 1.0;
    } while (fabs(prod - prev_prod) > eps);
    *res = prod;
    return STATUS_OK;
}

double func_sqr_minus_2(double x) { return x * x - 2.0; }
status_code_t calc_sqrt2_equation(double eps, double *res) {
    return solve_dichotomy(func_sqr_minus_2, 1.0, 2.0, eps, res);
}

status_code_t calc_gamma_limit(double eps, double *res) {
    double prev = 0.0;
    double current = 0.0;
    for (int m = 1; m <= 20; m++) { 
        prev = current;
        current = 0.0;
        double C_mk = 1.0;
        for (int k = 1; k <= m; k++) {
            C_mk = C_mk * (m - k + 1) / k;
            double term = C_mk * (k % 2 == 0 ? 1.0 : -1.0) / k * log(tgamma(k + 1));
            current += term;
        }
        if (m > 5 && fabs(current - prev) < eps) break;
    }
    *res = current;
    return STATUS_OK;
}

status_code_t calc_gamma_series(double eps, double *res) {
    double sum = 0.0;
    double term;
    long n = 1;
    do {
        term = 1.0 / (double)n - log(1.0 + 1.0 / (double)n);
        sum += term;
        n++;
        if (n > 100000000) break; 
    } while (term > eps);
    *res = sum;
    return STATUS_OK;
}

status_code_t calc_gamma_equation(double eps, double *res) {
    int t = 2;
    double prev = 0.0;
    double lim_val = 0.0;
    do {
        prev = lim_val;
        double prod = 1.0;
        for (int p = 2; p <= t; p++) {
            if (is_prime(p)) {
                prod *= (double)(p - 1) / (double)p;
            }
        }
        lim_val = log(t) * prod;
        t++;
        if (t > 2000) break;
    } while (fabs(lim_val - prev) > eps);
    *res = -log(lim_val);
    return STATUS_OK;
}
