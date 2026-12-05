#include "array_sum.h"
#include "bench.h"
#include "cpu_features.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { TEST_MAX = 4097 };

typedef int64_t (*sum_fn)(const int64_t *, size_t);

typedef struct variant {
    const char *name;
    sum_fn function;
} variant;

static const variant correctness_variants[] = {
    {"asm_scalar", array_sum_asm},
    {"asm_unroll4", array_sum_unroll4_asm},
    {"asm_multi4", array_sum_multi4_asm},
    {"asm_sse2", array_sum_sse2_asm},
    {"asm_avx2", array_sum_avx2_asm},
};

static int run_correctness(void)
{
    static const size_t sizes[] = {0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 1024, TEST_MAX};
    int64_t values[TEST_MAX];
    const int has_avx2 = cpu_has_avx2();

    for (size_t i = 0; i < TEST_MAX; ++i) {
        values[i] = (int64_t)((i * 37U + 11U) % 2001U) - 1000;
    }

    for (size_t size_index = 0; size_index < sizeof(sizes) / sizeof(sizes[0]); ++size_index) {
        const size_t count = sizes[size_index];
        const int64_t expected = array_sum_scalar(values, count);

        for (size_t i = 0; i < sizeof(correctness_variants) / sizeof(correctness_variants[0]); ++i) {
            const variant *current = &correctness_variants[i];

            if (strcmp(current->name, "asm_avx2") == 0 && !has_avx2) {
                continue;
            }

            const int64_t actual = current->function(values, count);

            if (actual != expected) {
                fprintf(stderr,
                        "array_sum %s mismatch at count=%zu expected=%lld actual=%lld\n",
                        current->name,
                        count,
                        (long long)expected,
                        (long long)actual);
                return 1;
            }
        }
    }

    printf("array_sum correctness: all sizes passed%s\n", has_avx2 ? " (AVX2 tested)" : "");
    return 0;
}

static void run_benchmark(int quick)
{
    static const size_t sizes[] = {1024, 65536, 1048576};
    const size_t size_count = quick ? 2 : 3;
    const int repetitions = quick ? 4 : 9;
    const int has_avx2 = cpu_has_avx2();

    for (size_t size_index = 0; size_index < size_count; ++size_index) {
        const size_t count = sizes[size_index];
        int64_t *values = (int64_t *)malloc(count * sizeof(int64_t));

        if (values == NULL) {
            fprintf(stderr, "array_sum benchmark allocation failed\n");
            return;
        }

        for (size_t i = 0; i < count; ++i) {
            values[i] = (int64_t)((i * 37U + 11U) % 2001U) - 1000;
        }

        printf("\narray_sum n=%zu (%zu bytes)\n", count, count * sizeof(int64_t));

        {
            uint64_t best_ns = UINT64_MAX;
            int64_t checksum = 0;

            for (int repetition = 0; repetition < repetitions; ++repetition) {
                const uint64_t start = bench_now_ns();
                checksum = array_sum_scalar(values, count);
                const uint64_t elapsed = bench_now_ns() - start;

                if (elapsed < best_ns) {
                    best_ns = elapsed;
                }
            }

            bench_report("c_scalar", count, count * sizeof(int64_t), best_ns, (double)checksum);
        }

        for (size_t i = 0; i < sizeof(correctness_variants) / sizeof(correctness_variants[0]); ++i) {
            const variant *current = &correctness_variants[i];

            if (strcmp(current->name, "asm_avx2") == 0 && !has_avx2) {
                continue;
            }

            uint64_t best_ns = UINT64_MAX;
            int64_t checksum = 0;

            for (int repetition = 0; repetition < repetitions; ++repetition) {
                const uint64_t start = bench_now_ns();
                checksum = current->function(values, count);
                const uint64_t elapsed = bench_now_ns() - start;

                if (elapsed < best_ns) {
                    best_ns = elapsed;
                }
            }

            bench_report(current->name, count, count * sizeof(int64_t), best_ns, (double)checksum);
        }

        free(values);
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
