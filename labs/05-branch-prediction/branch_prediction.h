#ifndef BRANCH_PREDICTION_H
#define BRANCH_PREDICTION_H

#include <stddef.h>
#include <stdint.h>

int64_t count_above_scalar(const int64_t *values, size_t count, int64_t threshold);
int64_t count_above_branch_asm(const int64_t *values, size_t count, int64_t threshold);
int64_t count_above_branchless_asm(const int64_t *values, size_t count, int64_t threshold);

#endif
