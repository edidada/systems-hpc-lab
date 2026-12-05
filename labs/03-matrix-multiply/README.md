# Lab 03: Matrix Multiply

`matrix_multiply_asm` is a hand-written x86-64 kernel using the i-k-j loop
order. The destination row is cached in a register, and the inner `j` loop
updates two `double` elements at a time with SSE2.

The C implementation is the correctness reference; the assembly routine is the
lab implementation. Correctness cases include zero, odd, and small matrices.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target matrix_multiply_lab
ctest --test-dir build -C Release -R matrix_multiply --output-on-failure
```

## Benchmark

```bash
./build/bin/matrix_multiply_lab --bench
./build/bin/matrix_multiply_lab --bench --quick
```
