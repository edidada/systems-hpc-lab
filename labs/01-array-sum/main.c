#include "array_sum.h"

#include <inttypes.h>
#include <stdio.h>

enum { VALUE_COUNT = 1024 };

int main(void)
{
    int64_t values[VALUE_COUNT];

    for (size_t i = 0; i < VALUE_COUNT; ++i) {
        values[i] = (int64_t)i - 512;
    }

    const int64_t expected = array_sum_scalar(values, VALUE_COUNT);
    const int64_t actual = array_sum_asm(values, VALUE_COUNT);

    printf("array_sum scalar=%" PRId64 " asm=%" PRId64 "\n", expected, actual);

    if (actual != expected) {
        fprintf(stderr, "assembly result does not match scalar result\n");
        return 1;
    }

    return 0;
}
