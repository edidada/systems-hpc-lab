#include "branch_prediction.h"

#include <stdio.h>

enum { VALUE_COUNT = 8192 };

static int run_case(const char *name, const int64_t *values, size_t count, int64_t threshold)
{
    const int64_t expected = count_above_scalar(values, count, threshold);
    const int64_t branch = count_above_branch_asm(values, count, threshold);
    const int64_t branchless = count_above_branchless_asm(values, count, threshold);

    printf("branch_prediction %-8s scalar=%lld branch=%lld branchless=%lld\n",
           name,
           (long long)expected,
           (long long)branch,
           (long long)branchless);

    if (branch != expected || branchless != expected) {
        fprintf(stderr, "assembly result does not match scalar result\n");
        return 1;
    }

    return 0;
}

int main(void)
{
    int64_t ordered[VALUE_COUNT];
    int64_t pseudo_random[VALUE_COUNT];
    uint64_t state = 0x9e3779b97f4a7c15ULL;

    for (size_t i = 0; i < VALUE_COUNT; ++i) {
        ordered[i] = (int64_t)i - (int64_t)(VALUE_COUNT / 2);
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        pseudo_random[i] = (int64_t)(state % 2001ULL) - 1000;
    }

    if (run_case("ordered", ordered, VALUE_COUNT, 0) != 0) {
        return 1;
    }

    if (run_case("random", pseudo_random, VALUE_COUNT, 0) != 0) {
        return 1;
    }

    return 0;
}
