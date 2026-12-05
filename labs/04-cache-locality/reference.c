#include "cache_locality.h"

int64_t matrix_sum_rows_scalar(const int64_t *matrix, size_t n)
{
    int64_t sum = 0;
    const size_t total = n * n;

#if defined(_MSC_VER)
#pragma loop(no_vector)
#endif
    for (size_t i = 0; i < total; ++i) {
        sum += matrix[i];
    }

    return sum;
}

int64_t matrix_sum_cols_scalar(const int64_t *matrix, size_t n)
{
    int64_t sum = 0;

#if defined(_MSC_VER)
#pragma loop(no_vector)
#endif
    for (size_t col = 0; col < n; ++col) {
        for (size_t row = 0; row < n; ++row) {
            sum += matrix[row * n + col];
        }
    }

    return sum;
}
