# Lab 06: Vector Filter

`filter_ge_asm` compacts all signed 64-bit values greater than or equal to a
threshold into a contiguous output buffer and returns the number of values
written.

This is a data-dependent compaction workload: the output index advances only
for selected values. The C implementation is the reference used by CTest.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target vector_filter_lab
ctest --test-dir build -C Release -R vector_filter --output-on-failure
```
