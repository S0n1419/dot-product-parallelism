#pragma once

#include <cmath>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Dữ liệu đầu vào cho bài toán tích vô hướng.
// n là số phần tử của mỗi vectơ; a và b có cùng kích thước n.
struct InputData {
    std::size_t n;
    std::vector<double> a;
    std::vector<double> b;
};

namespace io_detail {

// Đọc đúng n phần tử từ một dòng; phát hiện cả dữ liệu thiếu và dữ liệu thừa.
inline std::vector<double> read_vector_line(const std::string& line,
                                            std::size_t n,
                                            const std::string& name) {
    std::istringstream stream(line);
    std::vector<double> result;
    result.reserve(n);

    for (std::size_t i = 0; i < n; ++i) {
        double value = 0.0;
        if (!(stream >> value) || !std::isfinite(value)) {
            throw std::runtime_error(
                "Vectơ " + name + " thiếu hoặc sai dữ liệu tại phần tử thứ " +
                std::to_string(i + 1) + "."
            );
        }
        result.push_back(value);
    }

    // Chỉ chấp nhận đúng n phần tử trên dòng tương ứng.
    std::string extra;
    if (stream >> extra) {
        throw std::runtime_error("Vectơ " + name + " có nhiều hơn " +
                                 std::to_string(n) + " phần tử.");
    }
    return result;
}

} // namespace io_detail


inline InputData read_input(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Không thể mở tệp đầu vào: " + file_path);
    }

    // Dòng 1: đọc n, yêu cầu n là số nguyên dương.
    std::string line;
    if (!std::getline(file, line)) {
        throw std::runtime_error("Tệp rỗng, không có kích thước n.");
    }
    std::istringstream size_stream(line);
    long long signed_n = 0;
    std::string extra;
    if (!(size_stream >> signed_n) || signed_n <= 0 || (size_stream >> extra)) {
        throw std::runtime_error("Dòng 1 không chứa đúng một số nguyên dương n.");
    }
    const auto n = static_cast<std::size_t>(signed_n);
    if (n > std::vector<double>().max_size()) {
        throw std::runtime_error("Kích thước n vượt quá giới hạn vectơ.");
    }

    // Dòng 2: đọc đủ n phần tử của vectơ A.
    if (!std::getline(file, line)) {
        throw std::runtime_error("Thiếu dòng dữ liệu của vectơ A.");
    }
    std::vector<double> a = io_detail::read_vector_line(line, n, "A");

    // Dòng 3: đọc đủ n phần tử của vectơ B.
    if (!std::getline(file, line)) {
        throw std::runtime_error("Thiếu dòng dữ liệu của vectơ B.");
    }
    std::vector<double> b = io_detail::read_vector_line(line, n, "B");

    // Không chấp nhận dữ liệu ngoài ba dòng quy định.
    while (std::getline(file, line)) {
        if (line.find_first_not_of(" \t\r\n") != std::string::npos) {
            throw std::runtime_error("Tệp có dữ liệu thừa sau vectơ B.");
        }
    }
    if (file.bad()) {
        throw std::runtime_error("Có lỗi khi đọc tệp đầu vào: " + file_path);
    }

    return InputData{n, std::move(a), std::move(b)};
}

// Cách gọi thay thế: truyền hai vectơ để nhận kết quả trực tiếp.
// Tiện cho chương trình chính khi chỉ cần a và b.
inline void read_input(const std::string& file_path,
                       std::vector<double>& a,
                       std::vector<double>& b) {
    InputData input = read_input(file_path);
    a = std::move(input.a);
    b = std::move(input.b);
}

// Ghi kết quả tính tích vô hướng ra tệp (giá trị tích vô hướng, n, số luồng, thời gian).
inline void write_result(const std::string& file_path,
                         double dot_result,
                         std::size_t n,
                         int num_threads,
                         double elapsed_time) {
    std::ofstream file(file_path, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Không thể mở tệp đầu ra: " + file_path);
    }

    file << "Ket qua tich vo huong: " << std::fixed << std::setprecision(6) << dot_result << " | "
         << "n = " << n << " | "
         << "So luong = " << num_threads << " | "
         << "Thoi gian = " << elapsed_time << " s\n";

    if (file.bad()) {
        throw std::runtime_error("Có lỗi khi ghi tệp đầu ra: " + file_path);
    }
}