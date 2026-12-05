# Lab 04: Cache Locality

Two assembly kernels compute the same matrix sum with different memory access
patterns:

- `matrix_sum_rows_asm` walks the matrix sequentially.
- `matrix_sum_cols_asm` strides through memory column by column.

The row-major path is cache-friendly; the column-major path exposes the cost of
poor locality. The C loops in `reference.c` only validate the assembly results.

Benchmark sizes cover L1/L2-resident and larger matrices so the access-pattern
effect can be measured.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target cache_locality_lab
ctest --test-dir build -C Release -R cache_locality --output-on-failure
```

## Benchmark

```bash
./build/bin/cache_locality_lab --bench
./build/bin/cache_locality_lab --bench --quick
```
