#include "dotprod/dot.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int g_failed = 0;

void expect_near(const std::string& case_name, double actual, double expected) {
    const double scale = std::max(1.0, std::abs(expected));
    const double tol = 1e-9 * scale;
    const double diff = std::abs(actual - expected);

    if (std::isnan(actual) || diff > tol) {
        std::cout << "[FAIL] " << case_name
                  << ": expected=" << expected
                  << ", actual=" << actual
                  << ", diff=" << diff << '\n';
        ++g_failed;
    } else {
        std::cout << "[PASS] " << case_name
                  << ": actual=" << actual << '\n';
    }
}

template <typename Func>
void expect_no_throw(const std::string& case_name, Func&& fn) {
    try {
        fn();
        std::cout << "[PASS] " << case_name << ": khong throw\n";
    } catch (const std::exception& e) {
        std::cout << "[FAIL] " << case_name
                  << ": bi throw ngoai le: " << e.what() << '\n';
        ++g_failed;
    } catch (...) {
        std::cout << "[FAIL] " << case_name
                  << ": bi throw ngoai le khong xac dinh\n";
        ++g_failed;
    }
}

template <typename Func>
void expect_throw_invalid(const std::string& case_name, Func&& fn) {
    try {
        fn();
        std::cout << "[FAIL] " << case_name
                  << ": khong throw std::invalid_argument nhu ky vong\n";
        ++g_failed;
    } catch (const std::invalid_argument& e) {
        std::cout << "[PASS] " << case_name
                  << ": da throw std::invalid_argument (" << e.what() << ")\n";
    } catch (const std::exception& e) {
        std::cout << "[FAIL] " << case_name
                  << ": throw sai loai ngoai le: " << e.what() << '\n';
        ++g_failed;
    } catch (...) {
        std::cout << "[FAIL] " << case_name
                  << ": throw ngoai le khong xac dinh\n";
        ++g_failed;
    }
}

} // namespace

int main() {
    // 1. Case cũ: 1M phần tử (0.5 * 2.0)
    {
        const std::size_t n = 1000000;
        std::vector<double> a(n, 0.5);
        std::vector<double> b(n, 2.0);
        const double expected = 1000000.0;
        expect_near("1M_serial", dot_serial(a, b), expected);
        expect_near("1M_parallel", dot_parallel(a, b), expected);
    }

    // 2. Rỗng: {} . {} = 0
    {
        std::vector<double> a{};
        std::vector<double> b{};
        expect_near("empty_serial", dot_serial(a, b), 0.0);
        expect_near("empty_parallel", dot_parallel(a, b), 0.0);
    }

    // 3. 1 phần tử: {3} . {4} = 12
    {
        std::vector<double> a{3.0};
        std::vector<double> b{4.0};
        expect_near("single_serial", dot_serial(a, b), 12.0);
        expect_near("single_parallel", dot_parallel(a, b), 12.0);
    }

    // 4. Lẻ: {1, 2, 3} . {4, 5, 6} = 32
    {
        std::vector<double> a{1.0, 2.0, 3.0};
        std::vector<double> b{4.0, 5.0, 6.0};
        expect_near("odd_serial", dot_serial(a, b), 32.0);
        expect_near("odd_parallel", dot_parallel(a, b), 32.0);
    }

    // 5. Âm/0: {1, -2, 0} . {3, 4, 5} = -5
    {
        std::vector<double> a{1.0, -2.0, 0.0};
        std::vector<double> b{3.0, 4.0, 5.0};
        expect_near("negative_zero_serial", dot_serial(a, b), -5.0);
        expect_near("negative_zero_parallel", dot_parallel(a, b), -5.0);
    }

    // 6. Ngẫu nhiên xác định: n = 10000, so serial vs parallel
    {
        const std::size_t n = 10000;
        std::vector<double> a(n);
        std::vector<double> b(n);
        for (std::size_t i = 0; i < n; ++i) {
            a[i] = static_cast<double>(i) * 0.1;
            b[i] = 1.0 / static_cast<double>(i + 1);
        }
        const double serial_val = dot_serial(a, b);
        const double parallel_val = dot_parallel(a, b);
        expect_near("deterministic_10k_serial_vs_parallel", parallel_val, serial_val);
    }

    // 7. Test riêng check_same_size(): cùng kích thước -> không throw
    {
        std::vector<double> a3{1.0, 2.0, 3.0};
        std::vector<double> b3{4.0, 5.0, 6.0};
        expect_no_throw("check_same_size_equal_3", [&]() {
            check_same_size(a3, b3);
        });

        std::vector<double> a0{};
        std::vector<double> b0{};
        expect_no_throw("check_same_size_equal_0", [&]() {
            check_same_size(a0, b0);
        });
    }

    // 8. Khác kích thước (3 vs 2, và 0 vs 1) -> throw std::invalid_argument
    {
        std::vector<double> a3{1.0, 2.0, 3.0};
        std::vector<double> b2{4.0, 5.0};

        expect_throw_invalid("check_same_size_mismatch_3_vs_2", [&]() {
            check_same_size(a3, b2);
        });
        expect_throw_invalid("dot_serial_mismatch_3_vs_2", [&]() {
            (void)dot_serial(a3, b2);
        });
        expect_throw_invalid("dot_parallel_mismatch_3_vs_2", [&]() {
            (void)dot_parallel(a3, b2);
        });

        std::vector<double> a0{};
        std::vector<double> b1{1.0};

        expect_throw_invalid("check_same_size_mismatch_0_vs_1", [&]() {
            check_same_size(a0, b1);
        });
        expect_throw_invalid("dot_serial_mismatch_0_vs_1", [&]() {
            (void)dot_serial(a0, b1);
        });
        expect_throw_invalid("dot_parallel_mismatch_0_vs_1", [&]() {
            (void)dot_parallel(a0, b1);
        });
    }

    if (g_failed > 0) {
        std::cout << "Tong so case FAIL: " << g_failed << '\n';
        return 1;
    }

    return 0;
}