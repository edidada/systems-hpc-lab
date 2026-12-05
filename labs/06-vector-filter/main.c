#include "vector_filter.h"
#include "bench.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { TEST_MAX = 4097 };

typedef size_t (*filter_fn)(const int64_t *, size_t, int64_t, int64_t *);

typedef struct variant {
    const char *name;
    filter_fn function;
} variant;

static const variant variants[] = {
    {"c_scalar", filter_ge_scalar},
    {"asm_scalar", filter_ge_asm},
};

static int check_case(const int64_t *input, size_t count, int64_t threshold)
{
    int64_t expected[TEST_MAX];
    int64_t actual[TEST_MAX];
    const size_t expected_count = filter_ge_scalar(input, count, threshold, expected);
    const size_t actual_count = filter_ge_asm(input, count, threshold, actual);

    if (actual_count != expected_count) {
        fprintf(stderr,
                "vector_filter count mismatch at count=%zu threshold=%lld: expected=%zu actual=%zu\n",
                count,
                (long long)threshold,
                expected_count,
                actual_count);
        return 1;
    }

    for (size_t i = 0; i < expected_count; ++i) {
        if (actual[i] != expected[i]) {
            fprintf(stderr,
                    "vector_filter output mismatch at count=%zu threshold=%lld index=%zu: expected=%lld actual=%lld\n",
                    count,
                    (long long)threshold,
                    i,
                    (long long)expected[i],
                    (long long)actual[i]);
            return 1;
        }
    }

    return 0;
}

static int run_correctness(void)
{
    static const size_t sizes[] = {0, 1, 2, 3, 17, TEST_MAX};
    static const int64_t thresholds[] = {-250, 0, 250};
    int64_t input[TEST_MAX];

    for (size_t i = 0; i < TEST_MAX; ++i) {
        input[i] = (int64_t)((i * 7919U) % 2001U) - 1000;
    }

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
        for (size_t j = 0; j < sizeof(thresholds) / sizeof(thresholds[0]); ++j) {
            if (check_case(input, sizes[i], thresholds[j]) != 0) {
                return 1;
            }
        }
    }

    printf("vector_filter correctness: all sizes passed\n");
    return 0;
}

static void benchmark_one(const char *name, filter_fn function, const int64_t *input, size_t count,
                          int64_t *output, int repetitions)
{
    uint64_t best_ns = UINT64_MAX;
    size_t checksum = 0;

    for (int repetition = 0; repetition < repetitions; ++repetition) {
        const uint64_t start = bench_now_ns();
        checksum = function(input, count, 250, output);
        const uint64_t elapsed = bench_now_ns() - start;

        if (elapsed < best_ns) {
            best_ns = elapsed;
        }
    }

    bench_report(name, count, count * sizeof(int64_t) * 2, best_ns, (double)checksum);
}

static void run_benchmark_case(size_t count, int repetitions)
{
    int64_t *input = (int64_t *)malloc(count * sizeof(int64_t));
    int64_t *output = (int64_t *)malloc(count * sizeof(int64_t));

    if (input == NULL || output == NULL) {
        fprintf(stderr, "vector_filter benchmark allocation failed\n");
        free(input);
        free(output);
        return;
    }

    for (size_t i = 0; i < count; ++i) {
        input[i] = (int64_t)((i * 7919U) % 2001U) - 1000;
    }

    printf("\nvector_filter n=%zu\n", count);

    for (size_t i = 0; i < sizeof(variants) / sizeof(variants[0]); ++i) {
        benchmark_one(variants[i].name, variants[i].function, input, count, output, repetitions);
    }

    free(input);
    free(output);
}

static void run_benchmark(int quick)
{
    static const size_t sizes[] = {1024, 65536, 1048576};
    const size_t size_count = quick ? 2 : 3;
    const int repetitions = quick ? 4 : 9;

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
