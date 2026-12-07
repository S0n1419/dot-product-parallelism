#pragma once

#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>
#include "dotprod/timer.hpp"

namespace dotprod {

// ============================================================
//  model: các lớp dữ liệu (Vector, InputData, OutputData)
// ============================================================
namespace model {

// Vectơ số thực double, sở hữu dữ liệu của mình.
class Vector {
public:
    using value_type     = double;
    using const_iterator = std::vector<double>::const_iterator;

    Vector() = default;
    explicit Vector(std::vector<double> values) : data_(std::move(values)) {}

    // Phân tích một dòng văn bản thành vectơ đúng n phần tử hữu hạn.
    // `name` chỉ dùng để tạo thông báo lỗi (ví dụ "A", "B").
    static Vector parse(const std::string& line, std::size_t n,
                        const std::string& name) {
        std::istringstream stream(line);
        std::vector<double> values;
        values.reserve(n);

        for (std::size_t i = 0; i < n; ++i) {
            double value;
            if (!(stream >> value) || !std::isfinite(value)) {
                throw std::runtime_error(
                    "Vector " + name + " is missing or has invalid data at element " +
                    std::to_string(i + 1) + ".");
            }
            values.push_back(value);
        }

        std::string extra;
        if (stream >> extra) {
            throw std::runtime_error(
                "Vector " + name + " has extra data (expected exactly " +
                std::to_string(n) + " elements).");
        }
        return Vector(std::move(values));
    }

    std::size_t size() const noexcept { return data_.size(); }
    bool empty() const noexcept { return data_.empty(); }

    double operator[](std::size_t i) const noexcept { return data_[i]; }
    double at(std::size_t i) const { return data_.at(i); }

    const double* data() const noexcept { return data_.data(); }
    const_iterator begin() const noexcept { return data_.begin(); }
    const_iterator end() const noexcept { return data_.end(); }

    const std::vector<double>& values() const& noexcept { return data_; }
    std::vector<double> release() && noexcept { return std::move(data_); }

private:
    std::vector<double> data_;
};

// Dữ liệu đầu vào: hai vectơ A, B cùng kích thước và không rỗng.
class InputData {
public:
    InputData(Vector a, Vector b) : a_(std::move(a)), b_(std::move(b)) {
        if (a_.empty() || a_.size() != b_.size()) {
            throw std::invalid_argument(
                "Input vectors must have the same number of elements and must not be empty.");
        }
    }

    std::size_t size() const noexcept { return a_.size(); }
    const Vector& a() const noexcept { return a_; }
    const Vector& b() const noexcept { return b_; }

    Vector take_a() && noexcept { return std::move(a_); }
    Vector take_b() && noexcept { return std::move(b_); }

private:
    Vector a_;
    Vector b_;
};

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

namespace detail {

// Bỏ UTF-8 BOM ở đầu dòng nếu có.
inline void strip_utf8_bom(std::string& line) {
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF) {
        line.erase(0, 3);
    }
}

// Đọc dòng kích thước n (số nguyên dương duy nhất).
inline std::size_t parse_size(std::string line) {
    strip_utf8_bom(line);

    std::istringstream stream(line);
    long long n_signed = 0;
    std::string extra;
    if (!(stream >> n_signed) || n_signed <= 0 || (stream >> extra)) {
        throw std::runtime_error(
            "The first line must contain exactly one positive integer n.");
    }

    const auto n = static_cast<std::size_t>(n_signed);
    if (n > std::vector<double>().max_size()) {
        throw std::runtime_error("Vector size n exceeds the supported limit.");
    }
    return n;
}

// Đọc một dòng từ file, ném lỗi nếu thiếu.
inline std::string require_line(std::ifstream& file, const std::string& message) {
    std::string line;
    if (!std::getline(file, line)) {
        throw std::runtime_error(message);
    }
    return line;
}

} // namespace detail

// Đọc file đầu vào: dòng 1 là n, dòng 2 là vectơ A, dòng 3 là vectơ B.
inline model::InputData read_input(const std::string& file_path = "input.txt") {
    std::ifstream file(file_path);
    if (!file) {
        throw std::runtime_error("Unable to open input file: " + file_path);
    }

    const std::size_t n = detail::parse_size(
        detail::require_line(file, "Input file is empty; missing vector size n."));

    model::Vector a = model::Vector::parse(
        detail::require_line(file, "Missing line containing vector A."), n, "A");
    model::Vector b = model::Vector::parse(
        detail::require_line(file, "Missing line containing vector B."), n, "B");

    std::string line;
    while (std::getline(file, line)) {
        if (line.find_first_not_of(" \t\r\n") != std::string::npos) {
            throw std::runtime_error("Extra data after the vector B line.");
        }
    }
    if (file.bad()) {
        throw std::runtime_error("Error while reading input file: " + file_path);
    }

    return model::InputData(std::move(a), std::move(b));
}

// Phiên bản tương thích cũ: trả về hai std::vector<double>.
inline void read_input(const std::string& file_path,
                       std::vector<double>& a,
                       std::vector<double>& b) {
    model::InputData data = read_input(file_path);
    a = std::move(data).take_a().release();
    b = std::move(data).take_b().release();
}

// Ghi kết quả và thống kê thời gian benchmark ra tệp CSV (nối thêm vào cuối).
inline void write_result(const std::string& file_path,
                         const model::OutputData& output) {
    // Xác định cần ghi header hay không TRƯỚC khi mở file. Không dùng
    // tellp() sau khi mở với std::ios::app: trên một số thư viện chuẩn
    // (đặc biệt MSVC) nó trả về 0 dù file đã có dữ liệu, khiến header
    // bị ghi lặp lại ở mỗi lần ghi nối tiếp.
    std::error_code ec;
    const auto existing_size = std::filesystem::file_size(file_path, ec);
    const bool need_header = ec || existing_size == 0;

    std::ofstream file(file_path, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open output file: " + file_path);
    }

    if (need_header) {
        file << "n,dot_product,threads," << timing::Stats::csv_header() << '\n';
    }
    file << output.size() << ','
         << std::fixed << std::setprecision(6) << output.dot_product() << ','
         << output.num_threads() << ','
         << output.timing_stats().to_csv() << '\n';

    if (!file) {
        throw std::runtime_error("Error while writing output file: " + file_path);
    }
}

} // namespace io
} // namespace dotprod
