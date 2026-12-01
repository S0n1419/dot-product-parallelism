#include <chrono>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#include "dotprod/io.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

namespace fs = std::filesystem;
using dotprod::io::read_input;
using dotprod::io::write_result;
using dotprod::model::Vector;
using dotprod::model::InputData;
using dotprod::model::OutputData;
using dotprod::timing::Stats;

// CHECK luôn hoạt động, kể cả khi biên dịch ở chế độ Release.
#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            throw std::logic_error("CHECK thất bại tại dòng " +               \
                                   std::to_string(__LINE__) + ": " +         \
                                   #condition);                             \
        }                                                                    \
    } while (false)

// Tạo thư mục kiểm thử riêng và tự xóa sau khi kết thúc.
class TempDirectory {
public:
    TempDirectory() {
        const auto id = std::chrono::steady_clock::now()
                            .time_since_epoch().count();
        const auto base = fs::temp_directory_path();
        for (int i = 0; i < 100; ++i) {
            path = base / ("dotprod_test_io_" + std::to_string(id) +
                           "_" + std::to_string(i));
            if (fs::create_directory(path)) {
                return;
            }
        }
        throw std::runtime_error("Không thể tạo thư mục kiểm thử tạm.");
    }

    ~TempDirectory() {
        std::error_code ec;
        fs::remove_all(path, ec);
    }

    TempDirectory(const TempDirectory&) = delete;
    TempDirectory& operator=(const TempDirectory&) = delete;

    fs::path path;
};

// Ghi dữ liệu mẫu vào file tạm, không tạo thêm fixture trong repo.
void write_temp(const fs::path& path, const std::string& content) {
    std::ofstream file(path, std::ios::binary);
    CHECK(file.is_open());
    file << content;
    file.close();
    CHECK(static_cast<bool>(file));
}

// Kiểm tra read_input có ném đúng loại ngoại lệ runtime_error hay không.
void expect_error(const fs::path& path) {
    bool rejected = false;
    try {
        read_input(path.string());
    } catch (const std::runtime_error&) {
        rejected = true;
    }
    if (!rejected) {
        throw std::logic_error("Không phát hiện dữ liệu lỗi: " + path.string());
    }
}

// Kiểm tra đọc file mẫu và overload tương thích với std::vector.
void test_read_input() {
    const std::string path = "examples/input.txt";
    const std::vector<double> expected_a{1, 2, 3, 4, 9, 10, 10, 8, 9};
    const std::vector<double> expected_b{2, 4, 5, 6, 8, 7, 8, 8, 9};

    const auto data = read_input(path);
    CHECK(data.size() == 9);
    CHECK(data.a().values() == expected_a);
    CHECK(data.b().values() == expected_b);

    double result = 0.0;
    for (std::size_t i = 0; i < data.size(); ++i) {
        result += data.a()[i] * data.b()[i];
    }
    CHECK(result == 416.0);

    std::vector<double> a, b;
    read_input(path, a, b);
    CHECK(a == data.a().values());
    CHECK(b == data.b().values());
}

// Kiểm tra các định dạng đầu vào không hợp lệ và UTF-8 BOM.
void test_invalid_input(const fs::path& dir) {
    expect_error(dir / "missing.txt");

    struct ErrorCase {
        const char* name;
        const char* content;
    };
    const ErrorCase cases[] = {
        {"empty.txt", ""},
        {"zero.txt", "0\n\n\n"},
        {"negative.txt", "-3\n1 2 3\n4 5 6\n"},
        {"short_a.txt", "3\n1 2\n4 5 6\n"},
        {"long_a.txt", "3\n1 2 3 4\n4 5 6\n"},
        {"short_b.txt", "3\n1 2 3\n4 5\n"},
        {"extra_line.txt", "3\n1 2 3\n4 5 6\n7\n"},
        {"nan.txt", "3\n1 nan 3\n4 5 6\n"},
        {"inf.txt", "3\n1 2 3\n4 inf 6\n"}
    };

    for (const auto& item : cases) {
        const auto path = dir / item.name;
        write_temp(path, item.content);
        expect_error(path);
    }

    // Tách hai literal để chữ số 3 không bị hiểu là một phần mã hex.
    const auto bom_path = dir / "bom.txt";
    write_temp(bom_path, "\xEF\xBB\xBF" "3\n1 2 3\n4 5 6\n");
    const auto data = read_input(bom_path.string());
    CHECK(data.size() == 3);
    const std::vector<double> expected_a{1, 2, 3};
    const std::vector<double> expected_b{4, 5, 6};
    CHECK(data.a().values() == expected_a);
    CHECK(data.b().values() == expected_b);
}

// Kiểm tra trực tiếp các lớp dữ liệu, không thông qua file.
void test_models() {
    const auto a = Vector::parse("1 2 3", 3, "A");
    const std::vector<double> expected{1, 2, 3};
    CHECK(a.size() == 3);
    CHECK(a.values() == expected);

    bool rejected = false;
    try {
        Vector::parse("1 2", 3, "A");
    } catch (const std::runtime_error&) {
        rejected = true;
    }
    CHECK(rejected);

    const InputData valid(a, a);
    CHECK(valid.size() == 3);

    rejected = false;
    try {
        InputData invalid(Vector(std::vector<double>{1, 2}),
                          Vector(std::vector<double>{1}));
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    CHECK(rejected);

    rejected = false;
    try {
        InputData invalid(Vector{}, Vector{});
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    CHECK(rejected);
}

// Đọc tất cả các dòng trong file CSV để kiểm tra nội dung.
std::vector<std::string> read_lines(const fs::path& path) {
    std::ifstream file(path);
    CHECK(file.is_open());
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    CHECK(!file.bad());
    return lines;
}

// Kiểm tra nội dung CSV và thao tác ghi nối tiếp.
void test_write_result(const fs::path& dir) {
    const auto path = dir / "result.csv";
    const auto stats = Stats::from_samples({0.1, 0.2, 0.3});
    const OutputData output(9, 416.0, 4, stats);
    const std::string header =
        "n,dot_product,threads,runs,min_s,median_s,mean_s,max_s,stddev_s";
    const std::string prefix = "9,416.000000,4,";
    const std::string expected_row =
        "9,416.000000,4,3,0.100000,0.200000,0.200000,0.300000,0.100000";

    write_result(path.string(), output);
    auto lines = read_lines(path);
    CHECK(lines.size() == 2);
    CHECK(lines[0] == header);
    CHECK(lines[1].compare(0, prefix.size(), prefix) == 0);
    CHECK(lines[1] == expected_row);

    // Lần ghi thứ hai phải giữ dữ liệu cũ, không lặp lại header.
    write_result(path.string(), output);
    lines = read_lines(path);
    CHECK(lines.size() == 3);
    CHECK(lines[0] == header);
    CHECK(lines[1] == expected_row);
    CHECK(lines[2] == expected_row);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    try {
        TempDirectory temp;
        test_read_input();
        std::cout << "[PASS] Đọc dữ liệu và overload tương thích.\n";
        test_invalid_input(temp.path);
        std::cout << "[PASS] Dữ liệu lỗi và UTF-8 BOM.\n";
        test_models();
        std::cout << "[PASS] Vector và InputData.\n";
        test_write_result(temp.path);
        std::cout << "[PASS] Ghi CSV và ghi nối tiếp.\n";
        std::cout << "Tất cả kiểm thử I/O đều đạt.\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Kiểm thử I/O thất bại: " << e.what() << '\n';
        return 1;
    }
}
