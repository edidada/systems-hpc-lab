#include "array_sum.h"

int64_t array_sum_scalar(const int64_t *values, size_t count)
{
    int64_t sum = 0;

#if defined(_MSC_VER)
#pragma loop(no_vector)
#endif
    for (size_t i = 0; i < count; ++i) {
        sum += values[i];
    }

    return sum;
}
