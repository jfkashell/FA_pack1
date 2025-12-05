#include <stdio.h>
#include <assert.h>
#include "func.h"

void run_tests() {
    bool res_bool;
    status_code_t st;

    st = check_multiple(10, 5, &res_bool);
    assert(st == STATUS_OK && res_bool == true);
    
    st = check_multiple(10, 3, &res_bool);
    assert(st == STATUS_OK && res_bool == false);
    
    st = check_multiple(0, 5, &res_bool);
    assert(st == STATUS_ERROR_INVALID_PARAMETER);
    
    st = check_multiple(5, 0, &res_bool);
    assert(st == STATUS_ERROR_INVALID_PARAMETER);

    roots_result_t res_q;
    double eps = 0.0001;

    st = solve_quadratic(eps, 1, -3, 2, &res_q);
    assert(st == STATUS_OK);
    assert(res_q.count == 2);
    assert((double_equals(res_q.x1, 2.0, eps) && double_equals(res_q.x2, 1.0, eps)) || 
           (double_equals(res_q.x1, 1.0, eps) && double_equals(res_q.x2, 2.0, eps)));

    st = solve_quadratic(eps, 1, 2, 1, &res_q);
    assert(st == STATUS_OK);
    assert(res_q.count == 1);
    assert(double_equals(res_q.x1, -1.0, eps));

    st = solve_quadratic(eps, 1, 0, 1, &res_q);
    assert(st == STATUS_OK);
    assert(res_q.count == 0);

    st = solve_quadratic(eps, 0, 2, -4, &res_q);
    assert(st == STATUS_OK);
    assert(res_q.count == 1);
    assert(double_equals(res_q.x1, 2.0, eps));

    st = check_right_triangle(eps, 3, 4, 5, &res_bool);
    assert(st == STATUS_OK && res_bool == true);

    st = check_right_triangle(eps, 3, 4, 6, &res_bool);
    assert(st == STATUS_OK && res_bool == false);

    st = check_right_triangle(eps, 5, 12, 13, &res_bool);
    assert(st == STATUS_OK && res_bool == true);

    st = check_right_triangle(eps, -3, 4, 5, &res_bool);
    assert(st == STATUS_ERROR_INVALID_PARAMETER);

    printf("All tests passed successfully!\n");
}

int main() {
    run_tests();
    return 0;
}