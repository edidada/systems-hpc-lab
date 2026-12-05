#include "matrix_multiply.h"

#include <stdio.h>

enum { MAX_SIZE = 33 };

static double absolute(double value)
{
    return value < 0.0 ? -value : value;
}

static int run_case(size_t n)
{
    double a[MAX_SIZE * MAX_SIZE];
    double b[MAX_SIZE * MAX_SIZE];
    double expected[MAX_SIZE * MAX_SIZE];
    double actual[MAX_SIZE * MAX_SIZE];
    const size_t total = n * n;

    for (size_t i = 0; i < total; ++i) {
        a[i] = (double)((int)((i * 13 + n * 7) % 19) - 9) / 4.0;
        b[i] = (double)((int)((i * 17 + n * 5) % 23) - 11) / 5.0;
        expected[i] = 0.0;
        actual[i] = 0.0;
    }

    matrix_multiply_scalar(a, b, expected, n);
    matrix_multiply_asm(a, b, actual, n);

    for (size_t i = 0; i < total; ++i) {
        const double scale = absolute(expected[i]) > 1.0 ? absolute(expected[i]) : 1.0;

        if (absolute(actual[i] - expected[i]) > 1e-9 * scale) {
            fprintf(stderr,
                    "matrix_multiply mismatch at n=%zu index=%zu expected=%.15f asm=%.15f\n",
                    n, i, expected[i], actual[i]);
            return 1;
        }
    }

    printf("matrix_multiply n=%zu ok\n", n);
    return 0;
}

int main(void)
{
    const size_t sizes[] = {0, 1, 2, 3, 16, 33};

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
        if (run_case(sizes[i]) != 0) {
            return 1;
        }
    }

    return 0;
}
