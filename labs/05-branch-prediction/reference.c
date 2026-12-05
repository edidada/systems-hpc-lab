#include "branch_prediction.h"

int64_t count_above_scalar(const int64_t *values, size_t count, int64_t threshold)
{
    int64_t result = 0;

    for (size_t i = 0; i < count; ++i) {
        if (values[i] > threshold) {
            ++result;
        }
    }

    return result;
}
