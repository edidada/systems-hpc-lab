# Benchmark Methodology

This document maps the code in `labs/` to
[`00-performance-optimization-roadmap.md`](00-performance-optimization-roadmap.md)
and records how the benchmarks should be interpreted.

## Optimization stages in the repository

| Roadmap stage | Where it is implemented |
| --- | --- |
| 1. C Scalar | `reference.c` / `scalar.c` in every lab |
| 2. ASM Scalar | `array_sum_asm`, `dot_product_asm_scalar`, and the scalar labs |
| 3. Loop Unrolling | `array_sum_unroll4_asm`, `dot_product_asm_unroll4` |
| 4. Multiple Accumulators | `array_sum_multi4_asm`, `dot_product_asm_multi4` |
| 5. SIMD | `array_sum_sse2_asm`, `array_sum_avx2_asm`, `dot_product_asm`, `dot_product_asm_avx2`, `matrix_multiply_asm` |
| 5. Runtime CPU dispatch | `asm/cpu_features.asm` + `cpu_has_avx2()` in the harness |
| 6. Cache & memory | `labs/04-cache-locality`, matrix benchmark sizes |
| 7. Multicore & NUMA | Not implemented yet |

## Running correctness tests

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Every lab uses boundary sizes including zero, odd counts, and SIMD tail sizes.
Floating-point labs use a relative tolerance because SIMD changes the
association order of the reduction.

## Running benchmarks

Each executable accepts `--bench`, optionally with `--quick`:

```bash
./build/bin/array_sum_lab --bench
./build/bin/dot_product_lab --bench
./build/bin/matrix_multiply_lab --bench
./build/bin/cache_locality_lab --bench
./build/bin/branch_prediction_lab --bench
./build/bin/vector_filter_lab --bench
```

On a multi-config generator:

```powershell
.\build\bin\Release\array_sum_lab.exe --bench
```

The harness reports:

- best elapsed time in milliseconds
- nanoseconds per element
- effective GB/s based on the bytes passed by the lab
- a checksum that prevents the result from being discarded

## Disassembly

Use the platform disassembler to inspect the generated kernels:

```bash
objdump -d -M intel build/bin/dot_product_lab
```

```powershell
dumpbin /disasm build\bin\Release\dot_product_lab.exe
```

Look for loop unrolling, independent accumulators, vector loads, vector
arithmetic, horizontal reductions, and tail handling.

## Hardware counters

On Linux with `perf` available:

```bash
perf stat -e cycles,instructions,cache-references,cache-misses,branch-misses \
  ./build/bin/dot_product_lab
```

The CI runners do not expose stable hardware counters, so the benchmark is a
functional smoke test there.

## Measurement caveats

- Results from shared GitHub runners are only a smoke test, not a stable
  performance baseline.
- Use a quiet machine, a fixed CPU governor, and repeated runs for real
  comparisons.
- The GB/s value is a workload-specific effective bandwidth, not a replacement
  for hardware counters.
- Hardware performance counters such as `perf stat` should be collected
  separately on supported Linux systems.
- AVX2 variants run only when `cpu_has_avx2()` returns true. SSE2 is the
  baseline because every x86-64 CPU supports it.
- The C reference loops are built without auto-vectorization so that the
  `c_scalar` baseline remains scalar. GCC/Clang receive `-fno-*-vectorize`;
  MSVC loops use `#pragma loop(no_vector)`.
