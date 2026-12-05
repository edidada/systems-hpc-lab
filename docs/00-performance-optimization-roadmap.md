# 高性能计算性能优化演进路线

## 1. C Scalar（C 语言标量计算）

- 高级语言基准实现
- 基础算法与数据结构
- 单元素串行计算
- 编译器优化等级（-O0、-O1、-O2、-O3）
- 建立正确性验证与性能测试基线

↓

## 2. ASM Scalar（汇编标量计算）

- CPU 通用寄存器（GPR）
- 汇编指令与机器码
- 函数调用约定（ABI）
- 内存寻址方式（Addressing Modes）
- FLAGS 寄存器与条件跳转
- C/C++ 与 ASM 混合编程
- 跨平台汇编实现（Windows、Linux、macOS）
- 对比 C Scalar 与 ASM Scalar 的性能差异

## 3. Loop Unrolling（循环展开）

- 减少循环控制指令
- 减少条件跳转次数
- 降低循环控制开销
- 2 倍、4 倍、8 倍循环展开
- 剩余元素处理（Tail Processing）
- 指令数量与代码体积之间的权衡

## 4. Multiple Accumulators（多累加器）

- 减少数据依赖（Data Dependency）
- 缩短指令依赖链（Dependency Chain）
- 指令级并行（ILP）
- 乱序执行（Out-of-Order Execution）
- 超标量架构（Superscalar Architecture）
- 指令延迟（Instruction Latency）
- 指令吞吐量（Instruction Throughput）
- 多累加器结果归约（Reduction）

## 5. SIMD（单指令多数据）

- 数据级并行（Data-Level Parallelism）
- 编译器自动向量化（Auto Vectorization）
- SIMD Intrinsics
- 手写 SIMD 汇编
- SSE / SSE2 / SSE4
- AVX / AVX2 / AVX-512
- ARM NEON / SVE / SVE2
- RISC-V Vector Extension（RVV）
- 向量寄存器（XMM、YMM、ZMM）
- 向量加载与存储（Vector Load/Store）
- 向量累加与水平归约（Horizontal Reduction）
- 内存对齐（Memory Alignment）
- CPU 特性检测（CPU Feature Detection）
- 运行时指令集分发（Runtime Dispatch）

## 6. Cache & Memory Optimization（缓存与内存优化）

- CPU Cache 层次结构（L1、L2、L3）
- Cache Line
- Cache Hit / Cache Miss
- 时间局部性（Temporal Locality）
- 空间局部性（Spatial Locality）
- 内存预取（Memory Prefetching）
- 硬件预取与软件预取
- 内存访问模式（Memory Access Pattern）
- 顺序访问与随机访问
- 内存带宽（Memory Bandwidth）
- 内存访问延迟（Memory Latency）
- TLB 与大页内存（Huge Pages）
- 数据布局优化（AoS vs SoA）
- 分块计算（Blocking / Tiling）
- Roofline Performance Model

## 7. Multicore & NUMA（多核并行与内存拓扑优化）

- 线程级并行（Thread-Level Parallelism）
- 多线程计算（Multithreading）
- 任务划分（Task Partitioning）
- 并行归约（Parallel Reduction）
- 线程池（Thread Pool）
- CPU Affinity（CPU 亲和性）
- False Sharing（伪共享）
- Cache Coherence（缓存一致性）
- 原子操作（Atomic Operations）
- 内存屏障（Memory Barrier）
- NUMA（Non-Uniform Memory Access）
- NUMA 内存分配与线程绑定
- 多核内存带宽竞争
- 负载均衡（Load Balancing）
- Amdahl's Law（阿姆达尔定律）
- 并行计算扩展性（Scalability）

## 性能优化演进路线总结

C Scalar
    ↓
ASM Scalar
    ↓
Loop Unrolling
    ↓
Multiple Accumulators
    ↓
SIMD（SSE2 / AVX2 / AVX-512 / NEON / RVV）
    ↓
Cache & Memory Optimization
    ↓
Multicore & NUMA

## 性能评估指标

- Execution Time：执行时间
- Speedup：加速比
- Throughput：计算吞吐量
- Latency：计算延迟
- Cycles Per Element：每元素 CPU 周期
- Instructions Per Element：每元素指令数
- IPC：每周期执行指令数
- CPU Utilization：CPU 利用率
- Cache Miss Rate：缓存未命中率
- Branch Miss Rate：分支预测失败率
- Memory Bandwidth：内存带宽
- Scalability：并行扩展性

## 工业级应用场景

- 数据库向量化执行引擎
- 数据库列式存储与扫描
- SQL 聚合算子（SUM、COUNT、MIN、MAX、AVG）
- 金融风险数值计算引擎
- 金融大数据报表计算引擎
- 科学计算
- 矩阵运算与线性代数
- 图像与视频处理
- 加密与压缩算法
- AI 推理计算引擎

## 实验验收标准

每一个优化阶段都需要提供：

1. Markdown 原理说明
2. 完整可运行的 C/C++/ASM 代码
3. 编译与运行命令
4. 正确性测试
5. 边界条件测试
6. 反汇编与机器码分析
7. Benchmark 性能测试
8. CPU 硬件性能计数器分析
9. 优化前后的性能对比
10. 适用场景与局限性分析

最终目标不是单纯实现计算功能，而是能够解释、验证并量化：

- 为什么这种优化有效？
- 优化解决了什么性能瓶颈？
- 在什么硬件条件下有效？
- 在什么数据规模下有效？
- 在什么情况下优化会失效？
- 如何将优化技术应用到工业级基础软件中？