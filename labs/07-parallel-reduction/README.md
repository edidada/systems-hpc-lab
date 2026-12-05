# Lab 07: Parallel Reduction

This lab covers the multicore stage of the roadmap. The arithmetic kernels are
still the NASM implementations from lab 01 (`array_sum_avx2_asm` or
`array_sum_sse2_asm`); C++ is used only as the threading and benchmarking
harness.

| Experiment | Kernel | Purpose |
| --- | --- | --- |
| Parallel reduction | `array_sum.asm` | Split the array into per-thread chunks and combine partial sums |
| False sharing | `false_sharing.asm` | Increment one counter per thread in a tight loop |

## Parallel reduction

`SumPool` keeps worker threads alive between runs. The main thread participates
in the reduction, so `threads=N` means N total workers including the caller. The
benchmark reports speedup and parallel efficiency relative to one thread.

Two workload sizes are used in a full run:

- 2 MiB: cache-resident, where scaling is limited by per-core work.
- 64 MiB: DRAM-resident, where the reduction usually saturates memory
  bandwidth and stops scaling.

`--quick` uses a single 8 MiB workload.

## False sharing

`increment_counter_asm` is a minimal `add qword [counter], 1` loop. The harness
runs one thread per counter in two layouts:

- packed: adjacent `int64_t` counters share cache lines.
- padded: each counter is aligned to 64 bytes.

The packed layout forces cache-line ping-pong between cores and is typically
several times slower even though the threads never touch the same variable.

`atomic_increment_asm` adds a `LOCK` prefix to the same loop. The harness also
compares it against the plain increment on a single thread, which isolates the
cost of the atomic read-modify-write and the implicit memory barrier. A locked
increment is usually several times slower per operation.

## Correctness

The test compares the parallel result against `array_sum_scalar` for sizes
`0, 1, 2, 3, 17, 1000, 1 MiB` and thread counts 1 through 8. It also validates
`increment_counter_asm` against known iteration counts.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target parallel_reduction_lab
ctest --test-dir build -C Release -R parallel_reduction --output-on-failure
```

## Benchmark

```bash
./build/bin/parallel_reduction_lab --bench
./build/bin/parallel_reduction_lab --bench --quick
```

Thread creation is excluded from the timed region. NUMA-aware placement and
OpenMP are not implemented yet.
