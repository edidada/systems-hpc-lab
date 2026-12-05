#include "dot_product.h"

#include <stdio.h>

enum { VALUE_COUNT = 4097 };

static double absolute(double value)
{
    return value < 0.0 ? -value : value;
}

int main(void)
{
    double a[VALUE_COUNT];
    double b[VALUE_COUNT];

    for (size_t i = 0; i < VALUE_COUNT; ++i) {
        a[i] = (double)((int)(i % 97) - 48) / 7.0;
        b[i] = (double)((int)(i % 89) - 44) / 11.0;
    }

    const double expected = dot_product_scalar(a, b, VALUE_COUNT);
    const double actual = dot_product_asm(a, b, VALUE_COUNT);
    const double scale = absolute(expected) > 1.0 ? absolute(expected) : 1.0;

    printf("dot_product scalar=%.15f asm=%.15f\n", expected, actual);

    if (absolute(actual - expected) > 1e-12 * scale) {
        fprintf(stderr, "assembly result does not match scalar result\n");
        return 1;
    }

    return 0;
}
