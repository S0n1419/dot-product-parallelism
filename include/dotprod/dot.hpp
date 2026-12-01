#pragma once
#include <vector>
#include <omp.h>
#include <cstddef>

inline double dot_serial(const std::vector<double>& a,
                         const std::vector<double>& b) {
    double s = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i) s += a[i] * b[i];
    return s;
}

inline double dot_parallel(const std::vector<double>& a,
                           const std::vector<double>& b) {
    double s = 0.0;
    const long n = static_cast<long>(a.size());
    #pragma omp parallel for reduction(+:s) schedule(static)
    for (long i = 0; i < n; ++i) s += a[i] * b[i];
    return s;
}