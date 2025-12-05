#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "func.h"

double test_linear(double x) {
    return x;
}

double test_square(double x) {
    return x * x;
}

void run_tests() {
    printf("Running Task 6 tests...\n");
    double eps = 1e-5;
    double res;
    status_code_t st;

    st = calculate_integral(eps, test_linear, &res);
    assert(st == STATUS_OK);
    assert(fabs(res - 0.5) < eps * 10);
    printf("[PASS] Integrator linear (x)\n");

    st = calculate_integral(eps, test_square, &res);
    assert(st == STATUS_OK);
    assert(fabs(res - 1.0/3.0) < eps * 10);
    printf("[PASS] Integrator square (x^2)\n");

    assert(fabs(func_a(0.0) - 1.0) < 1e-9);
    assert(fabs(func_a(1.0) - log(2.0)) < 1e-9);
    printf("[PASS] Func A limits\n");

    assert(fabs(func_b(0.0) - 1.0) < 1e-9);
    printf("[PASS] Func B limits\n");

    assert(fabs(func_c(0.0) - 0.0) < 1e-9);
    double val_c = func_c(1.0); 
    assert(val_c > 0 && !isinf(val_c));
    printf("[PASS] Func C limits\n");

    assert(fabs(func_d(0.0) - 1.0) < 1e-9);
    assert(fabs(func_d(1.0) - 1.0) < 1e-9);
    printf("[PASS] Func D limits\n");

    printf("All tests passed!\n");
}

int main() {
    run_tests();
    return 0;
}