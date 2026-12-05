#ifndef FALSE_SHARING_H
#define FALSE_SHARING_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void increment_counter_asm(int64_t *counter, size_t iterations);
void atomic_increment_asm(int64_t *counter, size_t iterations);

#ifdef __cplusplus
}
#endif

#endif
