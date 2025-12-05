#include <stdio.h>
#include <assert.h>
#include "func.h"

void run_tests() {
    printf("Running logic tests...\n");

    unsigned int res;
    status_code_t st;

    st = get_nth_prime(1, &res);
    assert(st == STATUS_OK);
    assert(res == 2);
    printf("Test 1 (1st prime is 2): Passed\n");

    st = get_nth_prime(2, &res);
    assert(st == STATUS_OK);
    assert(res == 3);
    printf("Test 2 (2nd prime is 3): Passed\n");

    st = get_nth_prime(10, &res);
    assert(st == STATUS_OK);
    assert(res == 29);
    printf("Test 3 (10th prime is 29): Passed\n");

    unsigned int val;
    st = parse_uint("abc", &val);
    assert(st == STATUS_ERROR_INVALID_INPUT);
    printf("Test 4 (Invalid string): Passed\n");

    st = get_nth_prime(0, &res);
    assert(st == STATUS_ERROR_INVALID_INPUT);
    printf("Test 5 (0th prime error): Passed\n");

    printf("All tests passed successfully!\n");
}

int main() {
    run_tests();
    return 0;
}