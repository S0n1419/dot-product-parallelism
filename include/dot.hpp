#pragma once
#include <vector>
#include <cstddef>

// Tich vo huong song song bang OpenMP parallel for + reduction
inline double dot_parallel(const std::vector<double>& a,
                           const std::vector<double>& b) {
    double s = 0.0;
    const long n = static_cast<long>(a.size());
    #pragma omp parallel for reduction(+:s) schedule(static)
    for (long i = 0; i < n; ++i) s += a[i] * b[i];
    return s;
}