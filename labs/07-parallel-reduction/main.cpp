#include "array_sum.h"
#include "bench.h"
#include "cpu_features.h"
#include "false_sharing.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace {

constexpr unsigned kMaxThreads = 8;
constexpr size_t kMaxTestCount = 1U << 20;

using sum_fn = int64_t (*)(const int64_t *, size_t);

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4324) // Cache-line padding is intentional.
#endif

struct alignas(64) Partial {
    int64_t value;
};

struct alignas(64) PaddedCounter {
    int64_t value;
};

#if defined(_MSC_VER)
#pragma warning(pop)
#endif

int max_threads()
{
    unsigned hardware = std::thread::hardware_concurrency();

    if (hardware == 0) {
        hardware = 1;
    }

    return static_cast<int>(std::min(hardware, kMaxThreads));
}

sum_fn select_kernel()
{
    return cpu_has_avx2() ? array_sum_avx2_asm : array_sum_sse2_asm;
}

int64_t parallel_sum(const int64_t *values, size_t count, int threads, sum_fn kernel)
{
    if (count == 0) {
        return 0;
    }

    if (threads <= 1) {
        return kernel(values, count);
    }

    std::vector<Partial> partials(static_cast<size_t>(threads));
    std::vector<std::thread> workers;
    workers.reserve(static_cast<size_t>(threads));

    const size_t base = count / static_cast<size_t>(threads);
    const size_t remainder = count % static_cast<size_t>(threads);
    size_t offset = 0;

    for (int thread_index = 0; thread_index < threads; ++thread_index) {
        const size_t chunk = base + (static_cast<size_t>(thread_index) < remainder ? 1U : 0U);
        const int64_t *chunk_values = values + offset;
        offset += chunk;

        workers.emplace_back([&partials, thread_index, chunk_values, chunk, kernel] {
            partials[static_cast<size_t>(thread_index)].value = kernel(chunk_values, chunk);
        });
    }

    for (std::thread &worker : workers) {
        worker.join();
    }

    int64_t result = 0;

    for (const Partial &partial : partials) {
        result += partial.value;
    }

    return result;
}

// A persistent worker pool used only by the benchmark. Reusing threads keeps
// thread creation out of the timed region so the measured number reflects the
// reduction itself rather than pthread_create/join latency.
class SumPool {
public:
    explicit SumPool(int thread_count)
        : thread_count_(static_cast<size_t>(thread_count)),
          partials_(thread_count_)
    {
        if (thread_count_ > 1) {
            workers_.reserve(thread_count_ - 1);

            for (size_t index = 1; index < thread_count_; ++index) {
                workers_.emplace_back([this, index] { worker_loop(index); });
            }
        }
    }

    ~SumPool()
    {
        stop_.store(true, std::memory_order_release);
        epoch_.fetch_add(1, std::memory_order_release);

        for (std::thread &worker : workers_) {
            worker.join();
        }
    }

    SumPool(const SumPool &) = delete;
    SumPool &operator=(const SumPool &) = delete;

    int64_t run(const int64_t *values, size_t count, sum_fn kernel)
    {
        if (thread_count_ <= 1) {
            return kernel(values, count);
        }

        if (count == 0) {
            return 0;
        }

        base_ = count / thread_count_;
        remainder_ = count % thread_count_;
        values_ = values;
        kernel_ = kernel;

        pending_.store(thread_count_ - 1, std::memory_order_release);
        epoch_.fetch_add(1, std::memory_order_release);

        const size_t main_chunk = base_ + (remainder_ != 0 ? 1U : 0U);
        partials_[0] = kernel(values, main_chunk);

        while (pending_.load(std::memory_order_acquire) != 0) {
            std::this_thread::yield();
        }

        int64_t result = 0;

        for (int64_t value : partials_) {
            result += value;
        }

        return result;
    }

private:
    void worker_loop(size_t index)
    {
        uint64_t seen = 0;

        for (;;) {
            while (epoch_.load(std::memory_order_acquire) == seen &&
                   !stop_.load(std::memory_order_acquire)) {
                std::this_thread::yield();
            }

            if (stop_.load(std::memory_order_acquire)) {
                return;
            }

            seen = epoch_.load(std::memory_order_acquire);

            const size_t chunk = base_ + (index < remainder_ ? 1U : 0U);
            const size_t offset = index * base_ + std::min(index, remainder_);
            partials_[index] = kernel_(values_ + offset, chunk);

            pending_.fetch_sub(1, std::memory_order_release);
        }
    }

    size_t thread_count_;
    std::vector<int64_t> partials_;
    std::vector<std::thread> workers_;
    std::atomic<uint64_t> epoch_{0};
    std::atomic<size_t> pending_{0};
    std::atomic<bool> stop_{false};
    const int64_t *values_{nullptr};
    sum_fn kernel_{nullptr};
    size_t base_{0};
    size_t remainder_{0};
};

int run_correctness()
{
    const size_t sizes[] = {0, 1, 2, 3, 17, 1000, kMaxTestCount};
    std::vector<int64_t> values(kMaxTestCount);
    const sum_fn kernel = select_kernel();

    for (size_t i = 0; i < values.size(); ++i) {
        values[i] = static_cast<int64_t>((i * 37U + 11U) % 2001U) - 1000;
    }

    for (size_t size_index = 0; size_index < sizeof(sizes) / sizeof(sizes[0]); ++size_index) {
        const size_t count = sizes[size_index];
        const int64_t expected = array_sum_scalar(values.data(), count);

        for (int threads = 1; threads <= 8; ++threads) {
            const int64_t actual = parallel_sum(values.data(), count, threads, kernel);

            if (actual != expected) {
                std::fprintf(stderr,
                             "parallel_reduction mismatch at count=%zu threads=%d "
                             "expected=%lld actual=%lld\n",
                             count,
                             threads,
                             static_cast<long long>(expected),
                             static_cast<long long>(actual));
                return 1;
            }
        }
    }

    for (size_t iterations = 0; iterations < 1001; iterations += 100) {
        int64_t counter = 0;
        increment_counter_asm(&counter, iterations);

        if (counter != static_cast<int64_t>(iterations)) {
            std::fprintf(stderr, "increment_counter_asm mismatch at iterations=%zu\n", iterations);
            return 1;
        }

        counter = 0;
        atomic_increment_asm(&counter, iterations);

        if (counter != static_cast<int64_t>(iterations)) {
            std::fprintf(stderr, "atomic_increment_asm mismatch at iterations=%zu\n", iterations);
            return 1;
        }
    }

    std::printf("parallel_reduction correctness: all sizes passed (%s kernel)\n",
                cpu_has_avx2() ? "AVX2" : "SSE2");
    return 0;
}

void benchmark_parallel(int quick)
{
    struct workload {
        size_t count;
        const char *description;
    };

    std::vector<workload> workloads;

    if (quick) {
        workloads.push_back({size_t{1} << 20, "8 MiB"});
    } else {
        workloads.push_back({size_t{1} << 18, "2 MiB, L2/L3 resident"});
        workloads.push_back({size_t{1} << 23, "64 MiB, DRAM resident"});
    }

    const int thread_limit = max_threads();
    const int repetitions = quick ? 5 : 7;
    const int warmups = 1;
    const sum_fn kernel = select_kernel();

    size_t max_count = 0;

    for (const workload &current : workloads) {
        max_count = std::max(max_count, current.count);
    }

    std::vector<int64_t> values(max_count);

    for (size_t i = 0; i < max_count; ++i) {
        values[i] = static_cast<int64_t>((i * 37U + 11U) % 2001U) - 1000;
    }

    for (const workload &current : workloads) {
        std::printf("\nparallel_reduction n=%zu (%s) threads=%d kernel=%s\n",
                    current.count,
                    current.description,
                    thread_limit,
                    cpu_has_avx2() ? "AVX2" : "SSE2");

        uint64_t serial_ns = 0;

        for (int threads = 1; threads <= thread_limit; ++threads) {
            std::unique_ptr<SumPool> pool(new SumPool(threads));
            int64_t checksum = pool->run(values.data(), current.count, kernel);

            for (int warmup = 0; warmup < warmups; ++warmup) {
                checksum = pool->run(values.data(), current.count, kernel);
            }

            uint64_t best_ns = UINT64_MAX;

            for (int repetition = 0; repetition < repetitions; ++repetition) {
                const uint64_t start = bench_now_ns();
                checksum = pool->run(values.data(), current.count, kernel);
                const uint64_t elapsed = bench_now_ns() - start;

                if (elapsed < best_ns) {
                    best_ns = elapsed;
                }
            }

            const std::string label = "threads=" + std::to_string(threads);
            bench_report(label.c_str(),
                         current.count,
                         current.count * sizeof(int64_t),
                         best_ns,
                         static_cast<double>(checksum));

            if (threads == 1) {
                serial_ns = best_ns;
            } else if (best_ns != 0 && serial_ns != 0) {
                const double speedup = static_cast<double>(serial_ns) / static_cast<double>(best_ns);
                const double efficiency = speedup / static_cast<double>(threads) * 100.0;

                std::printf("  speedup %.2fx  efficiency %.1f%%\n", speedup, efficiency);
            }
        }
    }
}

uint64_t measure_counter_updates(int threads, size_t iterations, bool use_padding)
{
    std::vector<int64_t> packed;
    std::vector<PaddedCounter> padded;

    if (use_padding) {
        padded.resize(static_cast<size_t>(threads));
    } else {
        packed.assign(static_cast<size_t>(threads), 0);
    }

    std::atomic<int> ready{0};
    std::atomic<bool> go{false};
    std::vector<std::thread> workers;
    workers.reserve(static_cast<size_t>(threads));

    for (int thread_index = 0; thread_index < threads; ++thread_index) {
        int64_t *slot = use_padding ? &padded[static_cast<size_t>(thread_index)].value
                                    : &packed[static_cast<size_t>(thread_index)];

        workers.emplace_back([&ready, &go, slot, iterations] {
            ready.fetch_add(1, std::memory_order_release);

            while (!go.load(std::memory_order_acquire)) {
                std::this_thread::yield();
            }

            increment_counter_asm(slot, iterations);
        });
    }

    while (ready.load(std::memory_order_acquire) < threads) {
        std::this_thread::yield();
    }

    const uint64_t start = bench_now_ns();
    go.store(true, std::memory_order_release);

    for (std::thread &worker : workers) {
        worker.join();
    }

    return bench_now_ns() - start;
}

void benchmark_false_sharing(int quick)
{
    const int threads = max_threads();

    if (threads < 2) {
        std::printf("\nfalse_sharing skipped: at least two hardware threads are required\n");
        return;
    }

    const size_t iterations = quick ? 1000000 : 5000000;
    const int repetitions = quick ? 1 : 3;
    uint64_t packed_best = UINT64_MAX;
    uint64_t padded_best = UINT64_MAX;

    for (int repetition = 0; repetition < repetitions; ++repetition) {
        const uint64_t packed = measure_counter_updates(threads, iterations, false);
        const uint64_t padded = measure_counter_updates(threads, iterations, true);

        if (packed < packed_best) {
            packed_best = packed;
        }

        if (padded < padded_best) {
            padded_best = padded;
        }
    }

    std::printf("\nfalse_sharing threads=%d iterations=%zu\n", threads, iterations);
    std::printf("packed  %10.3f ms\n", static_cast<double>(packed_best) / 1000000.0);
    std::printf("padded  %10.3f ms\n", static_cast<double>(padded_best) / 1000000.0);

    if (padded_best != 0) {
        std::printf("packed/padded = %.2fx\n",
                    static_cast<double>(packed_best) / static_cast<double>(padded_best));
    }
}

void benchmark_atomics(int quick)
{
    const size_t iterations = quick ? 2000000 : 10000000;
    const int repetitions = quick ? 3 : 5;
    uint64_t plain_best = UINT64_MAX;
    uint64_t atomic_best = UINT64_MAX;
    int64_t observed = 0;

    for (int repetition = 0; repetition < repetitions; ++repetition) {
        int64_t counter = 0;
        uint64_t start = bench_now_ns();
        increment_counter_asm(&counter, iterations);
        uint64_t elapsed = bench_now_ns() - start;
        plain_best = std::min(plain_best, elapsed);
        observed = counter;

        counter = 0;
        start = bench_now_ns();
        atomic_increment_asm(&counter, iterations);
        elapsed = bench_now_ns() - start;
        atomic_best = std::min(atomic_best, elapsed);
        observed = counter;
    }

    const double plain_ns = static_cast<double>(plain_best) / static_cast<double>(iterations);
    const double atomic_ns = static_cast<double>(atomic_best) / static_cast<double>(iterations);

    std::printf("\natomic_ops iterations=%zu (checksum=%lld)\n",
                iterations,
                static_cast<long long>(observed));
    std::printf("plain   %10.3f ms  %.3f ns/op\n",
                static_cast<double>(plain_best) / 1000000.0,
                plain_ns);
    std::printf("locked  %10.3f ms  %.3f ns/op\n",
                static_cast<double>(atomic_best) / 1000000.0,
                atomic_ns);

    if (plain_best != 0) {
        std::printf("locked/plain = %.2fx\n",
                    static_cast<double>(atomic_best) / static_cast<double>(plain_best));
    }
}

} // namespace

int main(int argc, char **argv)
{
    bool benchmark = false;
    bool quick = false;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--bench") == 0) {
            benchmark = true;
        } else if (std::strcmp(argv[i], "--quick") == 0) {
            quick = true;
        } else {
            std::fprintf(stderr, "usage: %s [--bench [--quick]]\n", argv[0]);
            return 2;
        }
    }

    if (run_correctness() != 0) {
        return 1;
    }

    if (benchmark) {
        benchmark_parallel(quick);
        benchmark_false_sharing(quick);
        benchmark_atomics(quick);
    }

    return 0;
}
