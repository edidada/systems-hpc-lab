#include "vector_filter.h"

#include <stdio.h>

enum { INPUT_COUNT = 4097 };

int main(void)
{
    int64_t input[INPUT_COUNT];
    int64_t expected[INPUT_COUNT];
    int64_t actual[INPUT_COUNT];
    const int64_t threshold = 250;

    for (size_t i = 0; i < INPUT_COUNT; ++i) {
        input[i] = (int64_t)((i * 7919U) % 2001U) - 1000;
        expected[i] = 0;
        actual[i] = 0;
    }

    const size_t expected_count = filter_ge_scalar(input, INPUT_COUNT, threshold, expected);
    const size_t actual_count = filter_ge_asm(input, INPUT_COUNT, threshold, actual);

    printf("vector_filter scalar=%zu asm=%zu\n", expected_count, actual_count);

    if (actual_count != expected_count) {
        fprintf(stderr, "assembly count does not match scalar count\n");
        return 1;
    }

    for (size_t i = 0; i < expected_count; ++i) {
        if (actual[i] != expected[i]) {
            fprintf(stderr,
                    "assembly output mismatch at index=%zu expected=%lld asm=%lld\n",
                    i,
                    (long long)expected[i],
                    (long long)actual[i]);
            return 1;
        }
    }

    return 0;
}
