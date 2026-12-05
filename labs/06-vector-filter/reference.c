#include "vector_filter.h"

size_t filter_ge_scalar(const int64_t *input, size_t count, int64_t threshold, int64_t *output)
{
    size_t written = 0;

    for (size_t i = 0; i < count; ++i) {
        if (input[i] >= threshold) {
            output[written++] = input[i];
        }
    }

    return written;
}
