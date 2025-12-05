#include "func.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <epsilon>\n", argv[0]);
        return STATUS_ERROR_INVALID_PARAMETER;
    }

    double eps;
    if (string_to_double(argv[1], &eps) != STATUS_OK || eps <= 0 || eps >= 1) {
        printf("Error: Invalid epsilon (must be > 0 and < 1)\n");
        return STATUS_ERROR_INVALID_PARAMETER;
    }

    double res;
    
    printf("Calculations with epsilon = %e\n", eps);

    printf("\n[E] (Aim: ~2.71828)\n");
    calc_e_limit(eps, &res); printf("Limit:    %.10f\n", res);
    calc_e_series(eps, &res); printf("Series:   %.10f\n", res);
    calc_e_equation(eps, &res); printf("Equation: %.10f\n", res);

    printf("\n[PI] (Aim: ~3.14159)\n");
    calc_pi_limit(eps, &res); printf("Limit:    %.10f\n", res);
    calc_pi_series(eps, &res); printf("Series:   %.10f\n", res);
    calc_pi_equation(eps, &res); printf("Equation: %.10f\n", res);

    printf("\n[LN 2] (Aim: ~0.69314)\n");
    calc_ln2_limit(eps, &res); printf("Limit:    %.10f\n", res);
    calc_ln2_series(eps, &res); printf("Series:   %.10f\n", res);
    calc_ln2_equation(eps, &res); printf("Equation: %.10f\n", res);

    printf("\n[SQRT 2] (Aim: ~1.41421)\n");
    calc_sqrt2_limit(eps, &res); printf("Limit:    %.10f\n", res);
    calc_sqrt2_product(eps, &res); printf("Product:  %.10f\n", res);
    calc_sqrt2_equation(eps, &res); printf("Equation: %.10f\n", res);

    printf("\n[GAMMA] (Aim: ~0.57721)\n");
    calc_gamma_limit(eps, &res); printf("Limit:    %.10f\n", res);
    calc_gamma_series(eps, &res); printf("Series:   %.10f\n", res);
    calc_gamma_equation(eps, &res); printf("Eq/Prime: %.10f\n", res);

    return STATUS_OK;
}