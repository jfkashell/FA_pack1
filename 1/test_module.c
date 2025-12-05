#include <assert.h>
#include "func.h"

void run_tests() {
    long long val;
    bool is_prime;
    unsigned long long fact;
    status_code_t st;

    st = string_to_long("123", &val);
    assert(st == STATUS_OK && val == 123);
    st = string_to_long("12a", &val);
    assert(st == STATUS_ERROR_INVALID_INPUT);

    st = task_p(7, &is_prime);
    assert(st == STATUS_OK && is_prime == true);
    st = task_p(10, &is_prime);
    assert(st == STATUS_OK && is_prime == false);

    st = task_a(5, &val); 
    assert(st == STATUS_OK && val == 15);
    st = task_a(-5, &val);
    assert(st == STATUS_ERROR_INVALID_INPUT);

    st = task_f(5, &fact);
    assert(st == STATUS_OK && fact == 120);
    st = task_f(25, &fact);
    assert(st == STATUS_ERROR_OVERFLOW);
    
    printf("All manual assertions passed!\n");
}

int main() {
    run_tests();
    return 0;
}