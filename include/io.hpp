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

// Dữ liệu đầu vào của bài toán tích vô hướng.
struct InputData {
    std::size_t n;        // Số phần tử trong mỗi vectơ.
    std::vector<double> a;
    std::vector<double> b;
};

namespace io_detail {
inline std::vector<double> read_vector_line(const std::string& line,
                                            std::size_t n,
                                            const std::string& vector_name) {
    std::istringstream stream(line);
    std::vector<double> values;

    for (std::size_t i = 0; i < n; ++i) {
        double value;
        if (!(stream >> value) || !std::isfinite(value)) {
            throw std::runtime_error(
                "Vectơ " + vector_name + " thiếu hoặc sai dữ liệu từ phần tử thứ " +
                std::to_string(i + 1) + "."
            );
        }
        values.push_back(value);
    }


    std::string extra;
    if (stream >> extra) {
        throw std::runtime_error(
            "Vectơ " + vector_name + " có dữ liệu thừa (yêu cầu đúng " +
            std::to_string(n) + " phần tử)."
        );
    }
    return values;
}

} // namespace io_detail

inline InputData read_input(const std::string& file_path = "input.txt") {
    std::ifstream file(file_path);
    if (!file) {
        throw std::runtime_error("Không thể mở file đầu vào: " + file_path);
    }

    std::string line;
    if (!std::getline(file, line)) {
        throw std::runtime_error("File trống, không có kích thước n.");
    }

  
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF) {
        line.erase(0, 3);
    }

    std::istringstream size_stream(line);
    long long n_signed = 0;
    std::string extra;
    if (!(size_stream >> n_signed) || n_signed <= 0 || (size_stream >> extra)) {
        throw std::runtime_error("Dòng đầu phải chứa đúng một số nguyên dương n.");
    }
    const std::size_t n = static_cast<std::size_t>(n_signed);
    if (n > std::vector<double>().max_size()) {
        throw std::runtime_error("Kích thước n vượt quá giới hạn cho phép.");
    }

    if (!std::getline(file, line)) {
        throw std::runtime_error("Thiếu dòng chứa vectơ A.");
    }
    std::vector<double> a = io_detail::read_vector_line(line, n, "A");

    if (!std::getline(file, line)) {
        throw std::runtime_error("Thiếu dòng chứa vectơ B.");
    }
    std::vector<double> b = io_detail::read_vector_line(line, n, "B");

   
    while (std::getline(file, line)) {
        if (line.find_first_not_of(" \t\r\n") != std::string::npos) {
            throw std::runtime_error("Có dữ liệu thừa sau dòng vectơ B.");
        }
    }
    if (file.bad()) {
        throw std::runtime_error("Gặp lỗi trong lúc đọc file: " + file_path);
    }

    return {n, std::move(a), std::move(b)};
}

inline void read_input(const std::string& file_path,
                       std::vector<double>& a,
                       std::vector<double>& b) {
    InputData data = read_input(file_path);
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
