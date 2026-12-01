// Gom 4 thanh phan:
//   dotprod::timing::Timer          dong ho bam gio (start / stop / elapsed)
//   dotprod::timing::ScopedTimer    RAII: tu do khi ra khoi pham vi
//   dotprod::timing::benchmark()    chay ham nhieu lan, tra ve thong ke
//   dotprod::timing::do_not_optimize  ngan compiler loai bo phep tinh khong dung ket qua
#pragma once

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <numeric>
#include <string>
#include <vector>

namespace dotprod {
namespace timing {

// ---------------------------------------------------------------------------
// Timer: dung steady_clock (don dieu, khong bi anh huong khi doi gio he thong)
// ---------------------------------------------------------------------------
class Timer {
public:
    using clock = std::chrono::steady_clock;

    Timer() { start(); }

    void start() {
        begin_   = clock::now();
        running_ = true;
    }

    // Dung dong ho va tra ve so giay da troi qua
    double stop() {
        end_     = clock::now();
        running_ = false;
        return elapsed_sec();
    }

    // Co the goi khi dong ho dang chay (do "luy ke") hoac sau stop()
    double elapsed_sec() const {
        const auto e = running_ ? clock::now() : end_;
        return std::chrono::duration<double>(e - begin_).count();
    }
    double elapsed_ms() const { return elapsed_sec() * 1e3; }
    double elapsed_us() const { return elapsed_sec() * 1e6; }

private:
    clock::time_point begin_{}, end_{};
    bool running_ = false;
};

// ---------------------------------------------------------------------------
// ScopedTimer: ghi thoi gian vao bien ngoai khi doi tuong bi huy
//   double t;
//   { dotprod::timing::ScopedTimer s(t); work(); }   // t = thoi gian cua work()
// ---------------------------------------------------------------------------
class ScopedTimer {
public:
    explicit ScopedTimer(double &out_sec) : out_(out_sec) {}
    ~ScopedTimer() { out_ = timer_.stop(); }

    ScopedTimer(const ScopedTimer &)            = delete;
    ScopedTimer &operator=(const ScopedTimer &) = delete;

private:
    double &out_;
    Timer   timer_;
};

// ---------------------------------------------------------------------------
// do_not_optimize: ep compiler coi gia tri la "da duoc dung"
// ---------------------------------------------------------------------------
template <class T>
inline void do_not_optimize(const T &value) {
#if defined(__GNUC__) || defined(__clang__)
    asm volatile("" : : "r,m"(value) : "memory");
#else
    volatile char sink = *reinterpret_cast<const volatile char *>(&value);
    (void)sink;
#endif
}

// ---------------------------------------------------------------------------
// Stats: thong ke sau nhieu lan chay (don vi: giay)
// ---------------------------------------------------------------------------
struct Stats {
    std::size_t runs   = 0;
    double      min    = 0.0;
    double      max    = 0.0;
    double      mean   = 0.0;
    double      median = 0.0;
    double      stddev = 0.0;

    static Stats from_samples(std::vector<double> s) {
        Stats st;
        if (s.empty()) return st;
        std::sort(s.begin(), s.end());
        st.runs = s.size();
        st.min  = s.front();
        st.max  = s.back();
        st.mean = std::accumulate(s.begin(), s.end(), 0.0) / s.size();
        const std::size_t m = s.size() / 2;
        st.median = (s.size() % 2) ? s[m] : 0.5 * (s[m - 1] + s[m]);
        double var = 0.0;
        for (double x : s) var += (x - st.mean) * (x - st.mean);
        st.stddev = s.size() > 1 ? std::sqrt(var / (s.size() - 1)) : 0.0;
        return st;
    }

    static const char *csv_header() { return "runs,min_s,median_s,mean_s,max_s,stddev_s"; }

    std::string to_csv() const {
        char buf[256];
        std::snprintf(buf, sizeof buf, "%zu,%.6f,%.6f,%.6f,%.6f,%.6f",
                      runs, min, median, mean, max, stddev);
        return buf;
    }
};

// ---------------------------------------------------------------------------
// benchmark: chay fn() `repeats` lan (sau `warmup` lan chay lam nong)
// Nen bao cao median hoac min thay vi mean de giam anh huong cua nhieu he thong.
// ---------------------------------------------------------------------------
template <class Fn>
Stats benchmark(Fn &&fn, int repeats = 5, int warmup = 1) {
    for (int i = 0; i < warmup; ++i) fn();

    std::vector<double> samples;
    samples.reserve(repeats > 0 ? repeats : 0);
    for (int i = 0; i < repeats; ++i) {
        Timer t;
        fn();
        samples.push_back(t.stop());
    }
    return Stats::from_samples(std::move(samples));
}

// ---------------------------------------------------------------------------
// Tien ich cho bao cao song song hoa
// ---------------------------------------------------------------------------
inline double speedup(double t_serial, double t_parallel) {
    return t_parallel > 0.0 ? t_serial / t_parallel : 0.0;
}
inline double efficiency(double t_serial, double t_parallel, int threads) {
    return threads > 0 ? speedup(t_serial, t_parallel) / threads : 0.0;
}

}  // namespace timing
}  // namespace dotprod
