#include "dot_product.h"

double dot_product_scalar(const double *a, const double *b, size_t count)
{
    double sum = 0.0;

    for (size_t i = 0; i < count; ++i) {
        sum += a[i] * b[i];
    }

    return sum;
}
