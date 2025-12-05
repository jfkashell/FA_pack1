#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "func.h"

#define M_GAMMA 0.5772156649

void run_tests() {
    printf("Running math tests...\n");
    double eps = 1e-4;
    double res;
    status_code_t st;

    st = calc_e_series(eps, &res);
    assert(st == STATUS_OK);
    assert(fabs(res - M_E) < 1e-2);
    printf("[PASS] E\n");

    st = calc_pi_equation(eps, &res);
    assert(st == STATUS_OK);
    assert(fabs(res - M_PI) < 1e-2);
    printf("[PASS] PI\n");

    st = calc_ln2_equation(eps, &res);
    assert(st == STATUS_OK);
    assert(fabs(res - M_LN2) < 1e-2);
    printf("[PASS] LN2\n");

    st = calc_sqrt2_equation(eps, &res);
    assert(st == STATUS_OK);
    assert(fabs(res - M_SQRT2) < 1e-2);
    printf("[PASS] SQRT2\n");

    st = calc_gamma_limit(eps, &res);
    assert(st == STATUS_OK);
    assert(fabs(res - M_GAMMA) < 0.1); 
    printf("[PASS] GAMMA\n");

    printf("All tests passed!\n");
}

int main() {
    run_tests();
    return 0;
}