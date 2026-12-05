#ifndef CACHE_LOCALITY_H
#define CACHE_LOCALITY_H

#include <stddef.h>
#include <stdint.h>

int64_t matrix_sum_rows_scalar(const int64_t *matrix, size_t n);
int64_t matrix_sum_cols_scalar(const int64_t *matrix, size_t n);
int64_t matrix_sum_rows_asm(const int64_t *matrix, size_t n);
int64_t matrix_sum_cols_asm(const int64_t *matrix, size_t n);

#endif
