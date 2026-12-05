#include "dot_product.h"
#include "bench.h"
#include "cpu_features.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { TEST_MAX = 4097 };

typedef double (*dot_fn)(const double *, const double *, size_t);

typedef struct variant {
    const char *name;
    dot_fn function;
} variant;

static const variant asm_variants[] = {
    {"asm_scalar", dot_product_asm_scalar},
    {"asm_unroll4", dot_product_asm_unroll4},
    {"asm_multi4", dot_product_asm_multi4},
    {"asm_sse2", dot_product_asm},
    {"asm_avx2", dot_product_asm_avx2},
};

static double absolute(double value)
{
    return value < 0.0 ? -value : value;
}

static int close_enough(double expected, double actual)
{
    const double scale = absolute(expected) > 1.0 ? absolute(expected) : 1.0;

    return absolute(actual - expected) <= 1e-9 * scale;
}

static int run_correctness(void)
{
    static const size_t sizes[] = {0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, TEST_MAX};
    double a[TEST_MAX];
    double b[TEST_MAX];
    const int has_avx2 = cpu_has_avx2();

    for (size_t i = 0; i < TEST_MAX; ++i) {
        a[i] = (double)((int)(i % 97) - 48) / 7.0;
        b[i] = (double)((int)(i % 89) - 44) / 11.0;
    }

    for (size_t size_index = 0; size_index < sizeof(sizes) / sizeof(sizes[0]); ++size_index) {
        const size_t count = sizes[size_index];
        const double expected = dot_product_scalar(a, b, count);

        for (size_t i = 0; i < sizeof(asm_variants) / sizeof(asm_variants[0]); ++i) {
            const variant *current = &asm_variants[i];

            if (strcmp(current->name, "asm_avx2") == 0 && !has_avx2) {
                continue;
            }

            const double actual = current->function(a, b, count);

            if (!close_enough(expected, actual)) {
                fprintf(stderr,
                        "dot_product %s mismatch at count=%zu expected=%.15f actual=%.15f\n",
                        current->name,
                        count,
                        expected,
                        actual);
                return 1;
            }
        }
    }

    printf("dot_product correctness: all sizes passed%s\n", has_avx2 ? " (AVX2 tested)" : "");
    return 0;
}

static void benchmark_one(const char *name, dot_fn function, const double *a, const double *b,
                          size_t count, int repetitions)
{
    uint64_t best_ns = UINT64_MAX;
    double checksum = 0.0;

    for (int repetition = 0; repetition < repetitions; ++repetition) {
        const uint64_t start = bench_now_ns();
        const double result = function(a, b, count);
        const uint64_t elapsed = bench_now_ns() - start;

        if (elapsed < best_ns) {
            best_ns = elapsed;
        }

        checksum += result;
    }

    bench_report(name, count, count * sizeof(double) * 2, best_ns, checksum);
}

static void run_benchmark(int quick)
{
    static const size_t sizes[] = {1024, 65536, 1048576};
    const size_t size_count = quick ? 2 : 3;
    const int repetitions = quick ? 4 : 9;
    const int has_avx2 = cpu_has_avx2();

    for (size_t size_index = 0; size_index < size_count; ++size_index) {
        const size_t count = sizes[size_index];
        double *a = (double *)malloc(count * sizeof(double));
        double *b = (double *)malloc(count * sizeof(double));

        if (a == NULL || b == NULL) {
            fprintf(stderr, "dot_product benchmark allocation failed\n");
            free(a);
            free(b);
            return;
        }

        for (size_t i = 0; i < count; ++i) {
            a[i] = (double)((int)(i % 97) - 48) / 7.0;
            b[i] = (double)((int)(i % 89) - 44) / 11.0;
        }

        printf("\ndot_product n=%zu (%zu bytes)\n", count, count * sizeof(double) * 2);
        benchmark_one("c_scalar", dot_product_scalar, a, b, count, repetitions);

        for (size_t i = 0; i < sizeof(asm_variants) / sizeof(asm_variants[0]); ++i) {
            const variant *current = &asm_variants[i];

            if (strcmp(current->name, "asm_avx2") == 0 && !has_avx2) {
                continue;
            }

            benchmark_one(current->name, current->function, a, b, count, repetitions);
        }

        free(a);
        free(b);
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
