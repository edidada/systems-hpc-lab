#if !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#endif

#include "bench.h"

#include <stdio.h>

#if defined(_WIN32)
#include <windows.h>

uint64_t bench_now_ns(void)
{
    LARGE_INTEGER counter;
    LARGE_INTEGER frequency;

    QueryPerformanceCounter(&counter);
    QueryPerformanceFrequency(&frequency);

    return (uint64_t)(((double)counter.QuadPart * 1000000000.0) / (double)frequency.QuadPart);
}
#else
#include <time.h>

uint64_t bench_now_ns(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}
#endif

void bench_report(const char *label, size_t elements, size_t bytes, uint64_t elapsed_ns,
                  double checksum)
{
    const double seconds = (double)elapsed_ns / 1000000000.0;
    const double ns_per_element =
        elements == 0 ? 0.0 : (double)elapsed_ns / (double)elements;
    const double gigabytes_per_second =
        seconds == 0.0 ? 0.0 : ((double)bytes / seconds) / 1000000000.0;

    printf("%-28s %10.3f ms  %10.3f ns/elem  %8.2f GB/s  checksum=%.9g\n",
           label,
           (double)elapsed_ns / 1000000.0,
           ns_per_element,
           gigabytes_per_second,
           checksum);
}
