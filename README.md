# systems-hpc-lab

[![Ubuntu](https://github.com/edidada/systems-hpc-lab/actions/workflows/ubuntu.yml/badge.svg)](https://github.com/edidada/systems-hpc-lab/actions/workflows/ubuntu.yml)
[![Windows](https://github.com/edidada/systems-hpc-lab/actions/workflows/windows.yml/badge.svg)](https://github.com/edidada/systems-hpc-lab/actions/workflows/windows.yml)
[![macOS](https://github.com/edidada/systems-hpc-lab/actions/workflows/macos.yml/badge.svg)](https://github.com/edidada/systems-hpc-lab/actions/workflows/macos.yml)

高性能计算
目标： 理解 CPU 流水线、缓存、SIMD、AVX、并行计算与向量化执行，最终实现数据库计算算子和金融数值计算引擎。
重点： 不只是学习指令，而是对比普通 C、编译器自动向量化、Intrinsics 与手写汇编的性能。

systems-hpc-lab/
├── README.md
├── docs/
│   ├── 01-cpu-microarchitecture/
│   │   ├── cache-hierarchy.md
│   │   ├── pipeline.md
│   │   └── branch-prediction.md
│   ├── 02-simd/
│   │   ├── sse.md
│   │   ├── avx2.md
│   │   ├── avx512.md
│   │   └── arm-neon.md
│   ├── 03-parallel/
│   │   ├── openmp.md
│   │   └── false-sharing.md
│   ├── 04-database/
│   │   ├── vectorized-execution.md
│   │   ├── columnar-scan.md
│   │   └── hash-aggregation.md
│   └── 05-finance/
│       ├── monte-carlo.md
│       └── numerical-precision.md
│
├── examples/
│   ├── scalar/
│   ├── simd-intrinsics/
│   ├── asm/
│   └── multithreading/
│
├── labs/
│   ├── 01-array-sum/
│   ├── 02-dot-product/
│   ├── 03-matrix-multiply/
│   ├── 04-cache-locality/
│   ├── 05-branch-prediction/
│   └── 06-vector-filter/
│
├── projects/
│   ├── simd-math-library/
│   ├── mini-columnar-engine/
│   └── mini-risk-engine/
│
└── benchmarks/
    ├── results/
    └── methodology.md
建议每个性能实验提供四种实现：
labs/02-dot-product/
├── README.md
├── scalar.c
├── auto_vectorized.c
├── avx2_intrinsics.c
├── avx2_asm.S
├── benchmark.cpp
└── CMakeLists.txt

重点记录：
- 每秒吞吐量、延迟、加速比。
- CPU 型号、指令集、编译参数。
- 编译器是否自动向量化。
- 数据是否在 L1/L2/L3 Cache。
- 数值精度与溢出问题。
参考：
- DuckDB：向量化数据库执行引擎。
- Google Highway：跨平台 SIMD 库。
- OpenBLAS：高性能线性代数库。

## 当前可构建内容

七个实验的核心实现均为 NASM x86-64 汇编，C/C++ 代码只负责数据准备、正确性校验、线程调度和测试入口：

| 实验 | 汇编内核 | 说明 |
| --- | --- | --- |
| `labs/01-array-sum/` | `array_sum.asm` | 顺序数组求和 |
| `labs/02-dot-product/` | `dot_product.asm` | SSE2 双精度点积 |
| `labs/03-matrix-multiply/` | `matrix_multiply.asm` | i-k-j 矩阵乘法，SSE2 更新 |
| `labs/04-cache-locality/` | `cache_locality.asm` | 行优先/列优先访问对比 |
| `labs/05-branch-prediction/` | `branch_prediction.asm` | 分支版/无分支版计数 |
| `labs/06-vector-filter/` | `vector_filter.asm` | 条件过滤与连续写出 |
| `labs/07-parallel-reduction/` | `array_sum.asm` + `false_sharing.asm` | 多线程归约与 false sharing 对比 |

公共 ABI 宏位于 `asm/x86_64_abi.inc`，统一处理：

- Linux/macOS System V ABI 与 Windows Win64 ABI。
- Mach-O 符号前导下划线。
- ELF、COFF、Mach-O 的 C 符号命名。

每个实验的 CTest 都会用 C 参考实现校验汇编结果，并覆盖零长度、奇数长度和 SIMD 尾部等边界条件。仓库当前只支持 x86-64。

## 性能优化阶段

代码按照 [`docs/00-performance-optimization-roadmap.md`](docs/00-performance-optimization-roadmap.md) 逐步实现：

| 阶段 | 实现 |
| --- | --- |
| C Scalar | 各实验的 `reference.c` / `scalar.c` |
| ASM Scalar | `array_sum_asm`、`dot_product_asm_scalar` 等 |
| Loop Unrolling | `array_sum_unroll4_asm`、`dot_product_asm_unroll4` |
| Multiple Accumulators | `array_sum_multi4_asm`、`dot_product_asm_multi4` |
| SIMD | SSE2、AVX2 内核 |
| CPU 运行时分发 | `asm/cpu_features.asm` + `cpu_has_avx2()` |
| Cache & Memory | `labs/04-cache-locality` 与不同矩阵规模 |
| Multicore | `labs/07-parallel-reduction`：分块多线程归约、加速比与并行效率 |
| False Sharing | `labs/07-parallel-reduction`：紧凑计数器 vs 64 字节填充计数器 |
| NUMA | 尚未实现，当前只覆盖共享内存多核 |

AVX2 内核只在 `cpu_has_avx2()` 检测通过时执行；SSE2 作为所有 x86-64 CPU 的基线。多线程实验复用工作线程，避免把线程创建开销计入被测区间。

## Benchmark

所有实验都支持 `--bench`，可使用 `--quick` 减少运行次数：

```bash
./build/bin/array_sum_lab --bench
./build/bin/dot_product_lab --bench
./build/bin/matrix_multiply_lab --bench
./build/bin/cache_locality_lab --bench
./build/bin/branch_prediction_lab --bench
./build/bin/vector_filter_lab --bench
./build/bin/parallel_reduction_lab --bench
```

输出包含最佳耗时、每元素纳秒数、有效 GB/s 和 checksum。详细的测试方法与限制见
[`docs/01-benchmark-methodology.md`](docs/01-benchmark-methodology.md)。

## 本地构建

需要 CMake 3.20+、C 编译器和 NASM。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## 持续集成

GitHub Actions 使用三个独立工作流分别构建、测试并运行 `--bench --quick` 冒烟测试：

- `.github/workflows/ubuntu.yml`：Ubuntu x86-64
- `.github/workflows/windows.yml`：Windows x64
- `.github/workflows/macos.yml`：macOS x86-64（Intel runner）

CI 上的 benchmark 结果只用于验证功能，不作为稳定性能基线。
