#include <cmath>
#include <cstdio>
#include <vector>
#include "dotprod/dot.hpp"

int main() {
    std::vector<double> a(1'000'000, 0.5), b(1'000'000, 2.0);
    constexpr double expected = 1'000'000.0;
    double serial = dot_serial(a, b);
    double got = dot_parallel(a, b);
    bool ok = std::fabs(serial - expected) <= 1e-9 * expected &&
              std::fabs(got - expected) <= 1e-9 * expected;
    std::puts(ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}