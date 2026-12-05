#ifndef MATRIX_MULTIPLY_H
#define MATRIX_MULTIPLY_H

#include <stddef.h>

void matrix_multiply_scalar(const double *a, const double *b, double *c, size_t n);
void matrix_multiply_asm(const double *a, const double *b, double *c, size_t n);

#endif
