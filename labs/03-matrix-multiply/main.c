#include "matrix_multiply.h"
#include "bench.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_SIZE = 33 };

static double absolute(double value)
{
    return value < 0.0 ? -value : value;
}

static int run_case(size_t n)
{
    double a[MAX_SIZE * MAX_SIZE] = {0.0};
    double b[MAX_SIZE * MAX_SIZE] = {0.0};
    double expected[MAX_SIZE * MAX_SIZE] = {0.0};
    double actual[MAX_SIZE * MAX_SIZE] = {0.0};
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

    return 0;
}

static int run_correctness(void)
{
    const size_t sizes[] = {0, 1, 2, 3, 16, 33};

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
        if (run_case(sizes[i]) != 0) {
            return 1;
        }
    }

    printf("matrix_multiply correctness: all sizes passed\n");
    return 0;
}

static double checksum(const double *values, size_t count)
{
    double result = 0.0;

    for (size_t i = 0; i < count; ++i) {
        result += values[i];
    }

    return result;
}

static void run_benchmark_case(size_t n, int repetitions)
{
    const size_t total = n * n;
    double *a = (double *)malloc(total * sizeof(double));
    double *b = (double *)malloc(total * sizeof(double));
    double *c = (double *)malloc(total * sizeof(double));

    if (a == NULL || b == NULL || c == NULL) {
        fprintf(stderr, "matrix_multiply benchmark allocation failed\n");
        free(a);
        free(b);
        free(c);
        return;
    }

    for (size_t i = 0; i < total; ++i) {
        a[i] = (double)((int)((i * 13 + n * 7) % 19) - 9) / 4.0;
        b[i] = (double)((int)((i * 17 + n * 5) % 23) - 11) / 5.0;
        c[i] = 0.0;
    }

    printf("\nmatrix_multiply n=%zu (%zu output elements)\n", n, total);

    {
        uint64_t best_ns = UINT64_MAX;
        double sum = 0.0;

        for (int repetition = 0; repetition < repetitions; ++repetition) {
            const uint64_t start = bench_now_ns();
            matrix_multiply_scalar(a, b, c, n);
            const uint64_t elapsed = bench_now_ns() - start;

            if (elapsed < best_ns) {
                best_ns = elapsed;
            }

            sum = checksum(c, total);
        }

        bench_report("c_scalar", total, total * sizeof(double) * 3, best_ns, sum);
    }

    {
        uint64_t best_ns = UINT64_MAX;
        double sum = 0.0;

        for (int repetition = 0; repetition < repetitions; ++repetition) {
            const uint64_t start = bench_now_ns();
            matrix_multiply_asm(a, b, c, n);
            const uint64_t elapsed = bench_now_ns() - start;

            if (elapsed < best_ns) {
                best_ns = elapsed;
            }

            sum = checksum(c, total);
        }

        bench_report("asm_sse2", total, total * sizeof(double) * 3, best_ns, sum);
    }

    free(a);
    free(b);
    free(c);
}

static void run_benchmark(int quick)
{
    static const size_t sizes[] = {32, 64, 96};
    const size_t size_count = quick ? 2 : 3;
    const int repetitions = quick ? 3 : 5;

    for (size_t i = 0; i < size_count; ++i) {
        run_benchmark_case(sizes[i], repetitions);
    }
}

int main(int argc, char **argv)
{
    int benchmark = 0;
    int quick = 0;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--bench") == 0) {
            benchmark = 1;
        } else if (strcmp(argv[i], "--quick") == 0) {
            quick = 1;
        } else {
            fprintf(stderr, "usage: %s [--bench [--quick]]\n", argv[0]);
            return 2;
        }
    }

    if (run_correctness() != 0) {
        return 1;
    }

    if (benchmark) {
        run_benchmark(quick);
    }

    return 0;
}
