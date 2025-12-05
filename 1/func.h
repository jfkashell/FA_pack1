#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <ctype.h> 

typedef enum {
    STATUS_OK,
    STATUS_ERROR_INVALID_INPUT,
    STATUS_ERROR_MEMORY,
    STATUS_ERROR_EMPTY_INPUT
} status_code_t;

status_code_t parse_uint(const char *str, unsigned int *result);
status_code_t get_nth_prime(unsigned int n, unsigned int *result);

#endif