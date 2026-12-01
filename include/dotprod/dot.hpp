#pragma once
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>
#include <omp.h>

inline void check_same_size(const std::vector<double>& a,
                            const std::vector<double>& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument(
            "dot: kích thước hai vectơ khác nhau (" +
            std::to_string(a.size()) + " vs " + std::to_string(b.size()) + ")");
    }
}

inline double dot_serial(const std::vector<double>& a,
                         const std::vector<double>& b) {
    check_same_size(a, b);
    double s = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i) s += a[i] * b[i];
    return s;
}

inline double dot_parallel(const std::vector<double>& a,
                           const std::vector<double>& b) {
    check_same_size(a, b);          // phải nằm TRƯỚC vùng omp parallel
    double s = 0.0;
    const long n = static_cast<long>(a.size());
    #pragma omp parallel for reduction(+:s) schedule(static)
    for (long i = 0; i < n; ++i) s += a[i] * b[i];
    return s;
}