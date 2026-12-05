# Lab 01: Array Sum

The core kernels are hand-written NASM x86-64 assembly. The C implementation is
the correctness oracle.

| Variant | Purpose |
| --- | --- |
| `array_sum_asm` | ASM scalar baseline |
| `array_sum_unroll4_asm` | 4x loop unrolling |
| `array_sum_multi4_asm` | Four independent accumulators |
| `array_sum_sse2_asm` | SSE2, two 64-bit lanes |
| `array_sum_avx2_asm` | AVX2, four 64-bit lanes |

The test covers zero length, odd lengths, and SIMD tail sizes. AVX2 is executed
only when `cpu_has_avx2()` reports support.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target array_sum_lab
ctest --test-dir build -C Release -R array_sum --output-on-failure
```

## Benchmark

```bash
./build/bin/array_sum_lab --bench
./build/bin/array_sum_lab --bench --quick
```
