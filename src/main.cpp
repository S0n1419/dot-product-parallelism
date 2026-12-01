#include <cstdio>
#include <random>
#include <vector>
#include <omp.h>
#include "dotprod/dot.hpp"

int main() {
    const std::size_t n = 100'000'000;
    std::mt19937_64 rng(42);
    std::uniform_real_distribution<double> d(0.0, 1.0);
    std::vector<double> a(n), b(n);
    for (auto& x : a) x = d(rng);
    for (auto& x : b) x = d(rng);

    double t0 = omp_get_wtime();
    double p = dot_parallel(a, b);
    double t1 = omp_get_wtime();

    std::printf("parallel : %.6f  (%.3f s, %d threads)\n",
                p, t1 - t0, omp_get_max_threads());
}