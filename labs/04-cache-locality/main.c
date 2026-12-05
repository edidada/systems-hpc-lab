#include "cache_locality.h"
#include "bench.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int64_t (*sum_fn)(const int64_t *, size_t);

static int run_case(size_t n)
{
    const size_t total = n * n;
    int64_t *matrix = total == 0 ? NULL : (int64_t *)malloc(total * sizeof(int64_t));

    if (total != 0 && matrix == NULL) {
        fprintf(stderr, "cache_locality allocation failed\n");
        return 1;
    }

    for (size_t i = 0; i < total; ++i) {
        matrix[i] = (int64_t)((i * 17U) % 31U) - 15;
    }

    const int64_t rows_expected = matrix_sum_rows_scalar(matrix, n);
    const int64_t cols_expected = matrix_sum_cols_scalar(matrix, n);
    const int64_t rows_actual = matrix_sum_rows_asm(matrix, n);
    const int64_t cols_actual = matrix_sum_cols_asm(matrix, n);

    free(matrix);

    if (rows_expected != cols_expected || rows_actual != rows_expected ||
        cols_actual != cols_expected) {
        fprintf(stderr,
                "cache_locality mismatch at n=%zu rows=%lld cols=%lld asm_rows=%lld asm_cols=%lld\n",
                n,
                (long long)rows_expected,
                (long long)cols_expected,
                (long long)rows_actual,
                (long long)cols_actual);
        return 1;
    }

    return 0;
}

static int run_correctness(void)
{
    static const size_t sizes[] = {0, 1, 2, 3, 17, 64};

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
        if (run_case(sizes[i]) != 0) {
            return 1;
        }
    }

    printf("cache_locality correctness: all sizes passed\n");
    return 0;
}

static void benchmark_one(const char *name, sum_fn function, const int64_t *matrix, size_t n,
                          int repetitions)
{
    uint64_t best_ns = UINT64_MAX;
    int64_t checksum = 0;

    for (int repetition = 0; repetition < repetitions; ++repetition) {
        const uint64_t start = bench_now_ns();
        checksum = function(matrix, n);
        const uint64_t elapsed = bench_now_ns() - start;

        if (elapsed < best_ns) {
            best_ns = elapsed;
        }
    }

    bench_report(name, n * n, n * n * sizeof(int64_t), best_ns, (double)checksum);
}

static void run_benchmark_case(size_t n, int repetitions)
{
    const size_t total = n * n;
    int64_t *matrix = (int64_t *)malloc(total * sizeof(int64_t));

    if (matrix == NULL) {
        fprintf(stderr, "cache_locality benchmark allocation failed\n");
        return;
    }

    for (size_t i = 0; i < total; ++i) {
        matrix[i] = (int64_t)((i * 17U) % 31U) - 15;
    }

    printf("\ncache_locality n=%zu (%zu bytes)\n", n, total * sizeof(int64_t));
    benchmark_one("c_rows", matrix_sum_rows_scalar, matrix, n, repetitions);
    benchmark_one("c_cols", matrix_sum_cols_scalar, matrix, n, repetitions);
    benchmark_one("asm_rows", matrix_sum_rows_asm, matrix, n, repetitions);
    benchmark_one("asm_cols", matrix_sum_cols_asm, matrix, n, repetitions);

    free(matrix);
}

static void run_benchmark(int quick)
{
    static const size_t sizes[] = {64, 256, 1024};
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
