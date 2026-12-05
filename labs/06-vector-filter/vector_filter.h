#ifndef VECTOR_FILTER_H
#define VECTOR_FILTER_H

#include <stddef.h>
#include <stdint.h>

size_t filter_ge_scalar(const int64_t *input, size_t count, int64_t threshold, int64_t *output);
size_t filter_ge_asm(const int64_t *input, size_t count, int64_t threshold, int64_t *output);

#endif
