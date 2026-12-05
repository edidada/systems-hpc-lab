# Lab 01: Array Sum

The first assembly lab computes the sum of a signed 64-bit integer array.

- `array_sum_scalar` is the C reference implementation.
- `array_sum_asm` is a hand-written x86-64 NASM implementation.
- The program compares both results and returns a non-zero exit code on mismatch,
  so CTest can verify the assembly implementation.

The assembly uses the System V ABI on Linux/macOS and the Win64 ABI on Windows.
macOS symbols receive the leading underscore required by Mach-O.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```
