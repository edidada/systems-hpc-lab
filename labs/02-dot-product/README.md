# Lab 02: Dot Product

`dot_product` is the main optimization ladder in the repository. Every kernel
is written in NASM x86-64 assembly.

| Variant | Roadmap stage |
| --- | --- |
| `dot_product_asm_scalar` | ASM scalar |
| `dot_product_asm_unroll4` | Loop unrolling |
| `dot_product_asm_multi4` | Multiple accumulators |
| `dot_product_asm` | SSE2, two doubles per iteration |
| `dot_product_asm_avx2` | AVX2, eight doubles per iteration, two accumulators |

AVX2 is selected only after `asm/cpu_features.asm` verifies OSXSAVE, XCR0, and
the AVX2 CPUID bit. SSE2 is the portable baseline.

The C implementation is only the correctness oracle. Tests cover zero length,
odd lengths, and every SIMD tail size.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target dot_product_lab
ctest --test-dir build -C Release -R dot_product --output-on-failure
```

## Benchmark

```bash
./build/bin/dot_product_lab --bench
./build/bin/dot_product_lab --bench --quick
```
