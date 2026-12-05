# Lab 02: Dot Product

`dot_product_asm` is an SSE2 x86-64 kernel. It multiplies and accumulates two
`double` values per iteration, then reduces the two lanes and handles an odd
tail element.

The C implementation is the reference used by CTest; the core computation for
this lab is the assembly kernel.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target dot_product_lab
ctest --test-dir build -C Release -R dot_product --output-on-failure
```
