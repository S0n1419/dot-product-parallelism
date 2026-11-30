#pragma once

#include <cstddef>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <utility>
#include "timer.hpp"

namespace dotprod {

// ============================================================
//  model: các lớp dữ liệu (Vector, InputData, OutputData)
// ============================================================
namespace model {

// [Phần của Khánh Vân: Vector, InputData sẽ thêm vào đây]

// Dữ liệu đầu ra: kết quả tích vô hướng + thông tin benchmark.
class OutputData {
public:
    OutputData(std::size_t n, double dot_product, int num_threads,
               timing::Stats timing_stats)
        : n_(n),
          dot_product_(dot_product),
          num_threads_(num_threads),
          timing_stats_(std::move(timing_stats)) {}

    std::size_t size() const noexcept { return n_; }
    double dot_product() const noexcept { return dot_product_; }
    int num_threads() const noexcept { return num_threads_; }
    const timing::Stats& timing_stats() const noexcept { return timing_stats_; }

private:
    std::size_t n_;
    double dot_product_;
    int num_threads_;
    timing::Stats timing_stats_;
};

} // namespace model

// ============================================================
//  io: các hàm đọc file đầu vào và ghi kết quả ra file
// ============================================================
namespace io {

// [Phần của Khánh Vân: namespace detail và read_input sẽ thêm vào đây]

// Ghi kết quả và thống kê thời gian benchmark ra tệp CSV (nối thêm vào cuối).
inline void write_result(const std::string& file_path,
                         const model::OutputData& output) {
    std::ofstream file(file_path, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Không thể mở tệp đầu ra: " + file_path);
    }

    if (file.tellp() == std::streampos(0)) {
        file << "n,dot_product,threads," << timing::Stats::csv_header() << '\n';
    }
    file << output.size() << ','
         << std::fixed << std::setprecision(6) << output.dot_product() << ','
         << output.num_threads() << ','
         << output.timing_stats().to_csv() << '\n';

    if (!file) {
        throw std::runtime_error("Có lỗi khi ghi tệp đầu ra: " + file_path);
    }
}

} // namespace io
} // namespace dotprod