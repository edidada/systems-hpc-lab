#include "branch_prediction.h"
#include "bench.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { TEST_COUNT = 8192 };

typedef int64_t (*count_fn)(const int64_t *, size_t, int64_t);

typedef struct variant {
    const char *name;
    count_fn function;
} variant;

static const variant variants[] = {
    {"c_scalar", count_above_scalar},
    {"asm_branch", count_above_branch_asm},
    {"asm_branchless", count_above_branchless_asm},
};

static int check_case(const char *dataset, const int64_t *values, size_t count, int64_t threshold)
{
    const int64_t expected = count_above_scalar(values, count, threshold);

    for (size_t i = 1; i < sizeof(variants) / sizeof(variants[0]); ++i) {
        const int64_t actual = variants[i].function(values, count, threshold);

        if (actual != expected) {
            fprintf(stderr,
                    "branch_prediction %s %s mismatch at count=%zu threshold=%lld: expected=%lld actual=%lld\n",
                    dataset,
                    variants[i].name,
                    count,
                    (long long)threshold,
                    (long long)expected,
                    (long long)actual);
            return 1;
        }
    }

    return 0;
}

static int run_correctness(void)
{
    static const size_t sizes[] = {0, 1, 2, 3, 17, 8192};
    int64_t ordered[TEST_COUNT];
    int64_t pseudo_random[TEST_COUNT];
    uint64_t state = 0x9e3779b97f4a7c15ULL;

    for (size_t i = 0; i < TEST_COUNT; ++i) {
        ordered[i] = (int64_t)i - (int64_t)(TEST_COUNT / 2);
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        pseudo_random[i] = (int64_t)(state % 2001ULL) - 1000;
    }

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
        if (check_case("ordered", ordered, sizes[i], 0) != 0 ||
            check_case("ordered", ordered, sizes[i], 250) != 0 ||
            check_case("random", pseudo_random, sizes[i], 0) != 0 ||
            check_case("random", pseudo_random, sizes[i], -250) != 0) {
            return 1;
        }
    }

    printf("branch_prediction correctness: all sizes passed\n");
    return 0;
}

static void benchmark_one(const char *name, count_fn function, const int64_t *values, size_t count,
                          int repetitions)
{
    uint64_t best_ns = UINT64_MAX;
    int64_t checksum = 0;

    for (int repetition = 0; repetition < repetitions; ++repetition) {
        const uint64_t start = bench_now_ns();
        checksum = function(values, count, 0);
        const uint64_t elapsed = bench_now_ns() - start;

        if (elapsed < best_ns) {
            best_ns = elapsed;
        }
    }

    bench_report(name, count, count * sizeof(int64_t), best_ns, (double)checksum);
}

static void run_benchmark_dataset(const char *dataset, const int64_t *values, size_t count,
                                  int repetitions)
{
    printf("\nbranch_prediction %s n=%zu\n", dataset, count);

    for (size_t i = 0; i < sizeof(variants) / sizeof(variants[0]); ++i) {
        benchmark_one(variants[i].name, variants[i].function, values, count, repetitions);
    }
}

static void run_benchmark(int quick)
{
    const size_t count = quick ? 65536 : 1048576;
    const int repetitions = quick ? 4 : 9;
    int64_t *ordered = (int64_t *)malloc(count * sizeof(int64_t));
    int64_t *pseudo_random = (int64_t *)malloc(count * sizeof(int64_t));
    uint64_t state = 0x9e3779b97f4a7c15ULL;

    if (ordered == NULL || pseudo_random == NULL) {
        fprintf(stderr, "branch_prediction benchmark allocation failed\n");
        free(ordered);
        free(pseudo_random);
        return;
    }

    for (size_t i = 0; i < count; ++i) {
        ordered[i] = (int64_t)i - (int64_t)(count / 2);
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        pseudo_random[i] = (int64_t)(state % 2001ULL) - 1000;
    }

    run_benchmark_dataset("ordered", ordered, count, repetitions);
    run_benchmark_dataset("random", pseudo_random, count, repetitions);

    free(ordered);
    free(pseudo_random);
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
