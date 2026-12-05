#ifndef BENCH_H
#define BENCH_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint64_t bench_now_ns(void);
void bench_report(const char *label, size_t elements, size_t bytes, uint64_t elapsed_ns,
                  double checksum);

#ifdef __cplusplus
}
#endif

#endif
