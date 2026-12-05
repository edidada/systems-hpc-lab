#ifndef ARRAY_SUM_H
#define ARRAY_SUM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int64_t array_sum_scalar(const int64_t *values, size_t count);
int64_t array_sum_asm(const int64_t *values, size_t count);
int64_t array_sum_unroll4_asm(const int64_t *values, size_t count);
int64_t array_sum_multi4_asm(const int64_t *values, size_t count);
int64_t array_sum_sse2_asm(const int64_t *values, size_t count);
int64_t array_sum_avx2_asm(const int64_t *values, size_t count);

#ifdef __cplusplus
}
#endif

#endif
