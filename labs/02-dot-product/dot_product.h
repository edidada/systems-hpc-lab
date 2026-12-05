#ifndef DOT_PRODUCT_H
#define DOT_PRODUCT_H

#include <stddef.h>

double dot_product_scalar(const double *a, const double *b, size_t count);
double dot_product_asm(const double *a, const double *b, size_t count);
double dot_product_asm_scalar(const double *a, const double *b, size_t count);
double dot_product_asm_unroll4(const double *a, const double *b, size_t count);
double dot_product_asm_multi4(const double *a, const double *b, size_t count);
double dot_product_asm_avx2(const double *a, const double *b, size_t count);

#endif
