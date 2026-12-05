#include "cache_locality.h"

#include <stdio.h>

enum { MATRIX_SIZE = 64 };

int main(void)
{
    int64_t matrix[MATRIX_SIZE * MATRIX_SIZE];

    for (size_t i = 0; i < MATRIX_SIZE * MATRIX_SIZE; ++i) {
        matrix[i] = (int64_t)((i * 17) % 31) - 15;
    }

    const int64_t rows_expected = matrix_sum_rows_scalar(matrix, MATRIX_SIZE);
    const int64_t cols_expected = matrix_sum_cols_scalar(matrix, MATRIX_SIZE);
    const int64_t rows_actual = matrix_sum_rows_asm(matrix, MATRIX_SIZE);
    const int64_t cols_actual = matrix_sum_cols_asm(matrix, MATRIX_SIZE);

    printf("cache_locality rows=%lld cols=%lld asm_rows=%lld asm_cols=%lld\n",
           (long long)rows_expected,
           (long long)cols_expected,
           (long long)rows_actual,
           (long long)cols_actual);

    if (rows_expected != cols_expected || rows_actual != rows_expected ||
        cols_actual != cols_expected) {
        fprintf(stderr, "assembly result does not match scalar result\n");
        return 1;
    }

    return 0;
}
