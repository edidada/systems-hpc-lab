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

`labs/01-array-sum/` 提供第一个 x86-64 汇编实验：

- C 标量参考实现。
- NASM 手写数组求和实现，兼容 Linux/macOS 的 System V ABI 与 Windows 的 Win64 ABI。
- CTest 自动比对 C 与汇编结果。

## 本地构建

需要 CMake 3.20+、C 编译器和 NASM。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## 持续集成

GitHub Actions 使用三个独立工作流分别构建和测试：

- `.github/workflows/ubuntu.yml`：Ubuntu x86-64
- `.github/workflows/windows.yml`：Windows x64
- `.github/workflows/macos.yml`：macOS x86-64（Intel runner）
