#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#include "dotprod/io.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

// ============================================================
//  Macro kiểm tra (luôn hoạt động, kể cả khi build Release)
// ============================================================
#define CHECK(condition)                                                    \
    do {                                                                    \
        if (!(condition)) {                                                 \
            throw ::dotprod::test::TestFailure(                             \
                "CHECK thất bại tại dòng " + std::to_string(__LINE__) +     \
                ": " + #condition);                                         \
        }                                                                   \
    } while (false)

// So sánh số thực với dung sai tương đối.
#define CHECK_NEAR(got, expected)                                           \
    do {                                                                    \
        const double got_ = (got);                                          \
        const double expected_ = (expected);                                \
        const double tol_ = 1e-9 * std::max(1.0, std::fabs(expected_));     \
        if (!(std::fabs(got_ - expected_) <= tol_)) {                       \
            throw ::dotprod::test::TestFailure(                             \
                "CHECK_NEAR thất bại tại dòng " +                           \
                std::to_string(__LINE__) +                                  \
                ": got=" + std::to_string(got_) +                           \
                " expected=" + std::to_string(expected_));                  \
        }                                                                   \
    } while (false)

// Biểu thức phải ném đúng loại ngoại lệ ExType; loại khác đều bị coi là lỗi.
#define CHECK_THROWS(ExType, ...)                                           \
    do {                                                                    \
        bool thrown_ = false;                                               \
        try {                                                               \
            (void)(__VA_ARGS__);                                            \
        } catch (const ExType&) {                                           \
            thrown_ = true;                                                 \
        } catch (const std::exception& e_) {                                \
            throw ::dotprod::test::TestFailure(                             \
                "Sai loại ngoại lệ tại dòng " + std::to_string(__LINE__) +  \
                " (kỳ vọng " #ExType "): " + e_.what());                    \
        }                                                                   \
        if (!thrown_) {                                                     \
            throw ::dotprod::test::TestFailure(                             \
                "Không có ngoại lệ " #ExType " tại dòng " +                 \
                std::to_string(__LINE__));                                  \
        }                                                                   \
    } while (false)

namespace dotprod::test {

namespace fs = std::filesystem;
using io::read_input;
using io::write_result;
using model::InputData;
using model::OutputData;
using model::Vector;
using timing::Stats;

// ============================================================
//  Hạ tầng kiểm thử
// ============================================================

// Test thất bại.
class TestFailure : public std::logic_error {
public:
    using std::logic_error::logic_error;
};

// Test bị bỏ qua (thiếu điều kiện chạy, không phải lỗi).
class TestSkipped : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Chạy lần lượt các test; một test lỗi không làm mất kết quả của test khác.
class TestRunner {
public:
    using TestFn = std::function<void()>;

    void add(std::string name, TestFn fn) {
        tests_.emplace_back(std::move(name), std::move(fn));
    }

    // Trả về mã thoát: 0 nếu mọi test đều đạt hoặc được bỏ qua.
    int run() const {
        std::size_t passed = 0, failed = 0, skipped = 0;

        for (const auto& [name, fn] : tests_) {
            try {
                fn();
                ++passed;
                std::cout << "[PASS] " << name << '\n';
            } catch (const TestSkipped& e) {
                ++skipped;
                std::cout << "[SKIP] " << name << ": " << e.what() << '\n';
            } catch (const std::exception& e) {
                ++failed;
                std::cerr << "[FAIL] " << name << ": " << e.what() << '\n';
            }
        }

        std::cout << "Kết quả: " << passed << " đạt, " << failed
                  << " lỗi, " << skipped << " bỏ qua.\n";
        return failed == 0 ? 0 : 1;
    }

private:
    std::vector<std::pair<std::string, TestFn>> tests_;
};

// Thư mục tạm riêng cho test, tự xóa khi kết thúc.
class TempDirectory {
public:
    TempDirectory() {
        const auto id =
            std::chrono::steady_clock::now().time_since_epoch().count();
        const auto base = fs::temp_directory_path();
        for (int i = 0; i < 100; ++i) {
            path_ = base / ("dotprod_test_io_" + std::to_string(id) + "_" +
                            std::to_string(i));
            if (fs::create_directory(path_)) {
                return;
            }
        }
        throw std::runtime_error("Không thể tạo thư mục kiểm thử tạm.");
    }

    ~TempDirectory() {
        std::error_code ec;
        fs::remove_all(path_, ec);
    }

    TempDirectory(const TempDirectory&) = delete;
    TempDirectory& operator=(const TempDirectory&) = delete;

    const fs::path& path() const noexcept { return path_; }

private:
    fs::path path_;
};

// Các hàm tiện ích thao tác file/CSV dùng chung cho test.
namespace helper {

inline void write_text(const fs::path& path, const std::string& content) {
    std::ofstream file(path, std::ios::binary);
    CHECK(file.is_open());
    file << content;
    file.close();
    CHECK(static_cast<bool>(file));
}

inline std::vector<std::string> read_lines(const fs::path& path) {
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

inline std::vector<std::string> split_csv(const std::string& line) {
    std::vector<std::string> fields;
    std::istringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) {
        fields.push_back(field);
    }
    return fields;
}

inline double dot(const Vector& a, const Vector& b) {
    double sum = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        sum += a[i] * b[i];
    }
    return sum;
}

// Hợp đồng của read_input: mọi lỗi đọc/parse đều ném std::runtime_error.
inline void expect_read_error(const fs::path& path) {
    CHECK_THROWS(std::runtime_error, read_input(path.string()));
}

} // namespace helper

// ============================================================
//  Bộ test cho io.hpp
// ============================================================
class IoTestSuite {
public:
    IoTestSuite(fs::path dir, fs::path examples_input)
        : dir_(std::move(dir)), examples_input_(std::move(examples_input)) {}

    void register_all(TestRunner& runner) {
        runner.add("Vector: tạo, truy cập, duyệt, release",
                   [this] { test_vector_basics(); });
        runner.add("Vector::parse: dữ liệu lỗi",
                   [this] { test_vector_parse_errors(); });
        runner.add("InputData: kiểm tra hợp lệ và take_a/take_b",
                   [this] { test_input_data(); });
        runner.add("OutputData: các getter",
                   [this] { test_output_data(); });
        runner.add("read_input: file hợp lệ và overload tương thích",
                   [this] { test_read_valid(); });
        runner.add("read_input: CRLF, khoảng trắng, ký hiệu khoa học",
                   [this] { test_read_format_variants(); });
        runner.add("read_input: dữ liệu lỗi và UTF-8 BOM",
                   [this] { test_read_invalid(); });
        runner.add("read_input: smoke test file ví dụ",
                   [this] { test_examples_smoke(); });
        runner.add("write_result: nội dung CSV và ghi nối tiếp",
                   [this] { test_write_result(); });
        runner.add("write_result: không mở được tệp đầu ra",
                   [this] { test_write_result_bad_path(); });
    }

private:
    fs::path dir_;
    fs::path examples_input_;

    static Stats sample_stats() { return Stats::from_samples({0.1, 0.2, 0.3}); }

    // ---------- Vector ----------
    void test_vector_basics() {
        const Vector empty;
        CHECK(empty.empty());
        CHECK(empty.size() == 0);

        const auto v = Vector::parse("1 2 3", 3, "A");
        CHECK(!v.empty());
        CHECK(v.size() == 3);
        CHECK(v.values() == (std::vector<double>{1, 2, 3}));
        CHECK(v[1] == 2.0);
        CHECK(v.at(0) == 1.0);
        CHECK(v.at(2) == 3.0);
        CHECK(v.data() != nullptr);
        CHECK(v.data()[2] == 3.0);

        double sum = 0.0;
        for (double x : v) {
            sum += x;
        }
        CHECK_NEAR(sum, 6.0);
        CHECK(std::distance(v.begin(), v.end()) == 3);

        CHECK_THROWS(std::out_of_range, v.at(3));

        Vector movable = Vector::parse("5 6", 2, "A");
        const auto raw = std::move(movable).release();
        CHECK(raw == (std::vector<double>{5, 6}));
    }

    void test_vector_parse_errors() {
        CHECK_THROWS(std::runtime_error, Vector::parse("1 2", 3, "A"));
        CHECK_THROWS(std::runtime_error, Vector::parse("1 2 3 4", 3, "A"));
        CHECK_THROWS(std::runtime_error, Vector::parse("1 abc 3", 3, "A"));
        CHECK_THROWS(std::runtime_error, Vector::parse("1 nan 3", 3, "A"));
        CHECK_THROWS(std::runtime_error, Vector::parse("1 inf 3", 3, "A"));
        CHECK_THROWS(std::runtime_error, Vector::parse("", 1, "A"));

        // Thông báo lỗi phải nêu tên vectơ.
        try {
            (void)Vector::parse("1 2", 3, "XYZ");
            CHECK(false);
        } catch (const std::runtime_error& e) {
            CHECK(std::string(e.what()).find("XYZ") != std::string::npos);
        }
    }

    // ---------- InputData / OutputData ----------
    void test_input_data() {
        const auto a = Vector::parse("1 2 3", 3, "A");

        const InputData valid(a, a);
        CHECK(valid.size() == 3);
        CHECK(valid.a().values() == a.values());
        CHECK(valid.b().values() == a.values());

        CHECK_THROWS(std::invalid_argument,
                     InputData(Vector(std::vector<double>{1, 2}),
                               Vector(std::vector<double>{1})));
        CHECK_THROWS(std::invalid_argument, InputData(Vector{}, Vector{}));

        // take_a()/take_b(): chuyển quyền sở hữu, mỗi vectơ lấy một lần.
        InputData data(Vector(std::vector<double>{1, 2}),
                       Vector(std::vector<double>{3, 4}));
        const auto taken_a = std::move(data).take_a();
        CHECK(taken_a.values() == (std::vector<double>{1, 2}));
        const auto taken_b = std::move(data).take_b();
        CHECK(taken_b.values() == (std::vector<double>{3, 4}));
    }

    void test_output_data() {
        const OutputData output(9, 416.0, 4, sample_stats());
        CHECK(output.size() == 9);
        CHECK_NEAR(output.dot_product(), 416.0);
        CHECK(output.num_threads() == 4);
        CHECK(output.timing_stats().runs == 3);
        CHECK_NEAR(output.timing_stats().min, 0.1);
        CHECK_NEAR(output.timing_stats().median, 0.2);
        CHECK_NEAR(output.timing_stats().mean, 0.2);
        CHECK_NEAR(output.timing_stats().max, 0.3);
        CHECK_NEAR(output.timing_stats().stddev, 0.1);
    }

    // ---------- read_input ----------
    void test_read_valid() {
        const auto path = dir_ / "valid.txt";
        helper::write_text(path, "3\n1 2 3\n4 5 6\n");

        const auto data = read_input(path.string());
        CHECK(data.size() == 3);
        CHECK(data.a().values() == (std::vector<double>{1, 2, 3}));
        CHECK(data.b().values() == (std::vector<double>{4, 5, 6}));
        CHECK_NEAR(helper::dot(data.a(), data.b()), 32.0);

        // Overload tương thích với std::vector.
        std::vector<double> a, b;
        read_input(path.string(), a, b);
        CHECK(a == data.a().values());
        CHECK(b == data.b().values());
    }

    void test_read_format_variants() {
        // CRLF, khoảng trắng đầu/cuối dòng và dòng trống cuối file đều hợp lệ.
        const auto crlf = dir_ / "crlf.txt";
        helper::write_text(crlf, "3\r\n  1 2 3  \r\n4\t5 6\r\n\r\n\n");
        const auto d1 = read_input(crlf.string());
        CHECK(d1.a().values() == (std::vector<double>{1, 2, 3}));
        CHECK(d1.b().values() == (std::vector<double>{4, 5, 6}));

        // Số âm, số thập phân và ký hiệu khoa học.
        const auto sci = dir_ / "sci.txt";
        helper::write_text(sci, "3\n1e2 -2.5 0.5\n2 4 8\n");
        const auto d2 = read_input(sci.string());
        CHECK_NEAR(d2.a()[0], 100.0);
        CHECK_NEAR(d2.a()[1], -2.5);
        CHECK_NEAR(helper::dot(d2.a(), d2.b()), 200.0 - 10.0 + 4.0);
    }

    void test_read_invalid() {
        helper::expect_read_error(dir_ / "missing.txt");

        struct ErrorCase {
            const char* name;
            const char* content;
        };
        const ErrorCase cases[] = {
            {"empty.txt", ""},
            {"whitespace.txt", "   \n\t\n  \n"},
            {"zero.txt", "0\n\n\n"},
            {"negative.txt", "-3\n1 2 3\n4 5 6\n"},
            {"non_numeric_n.txt", "abc\n1 2 3\n4 5 6\n"},
            {"extra_size_token.txt", "3 4\n1 2 3\n4 5 6\n"},
            {"short_a.txt", "3\n1 2\n4 5 6\n"},
            {"long_a.txt", "3\n1 2 3 4\n4 5 6\n"},
            {"non_numeric.txt", "3\n1 abc 3\n4 5 6\n"},
            {"short_b.txt", "3\n1 2 3\n4 5\n"},
            {"missing_a.txt", "3\n"},
            {"missing_b.txt", "3\n1 2 3\n"},
            {"extra_line.txt", "3\n1 2 3\n4 5 6\n7\n"},
            {"nan.txt", "3\n1 nan 3\n4 5 6\n"},
            {"inf.txt", "3\n1 2 3\n4 inf 6\n"},
        };

        for (const auto& item : cases) {
            const auto path = dir_ / item.name;
            helper::write_text(path, item.content);
            helper::expect_read_error(path);
        }

        // Tách hai literal để chữ số 3 không bị hiểu là một phần mã hex.
        const auto bom_path = dir_ / "bom.txt";
        helper::write_text(bom_path, "\xEF\xBB\xBF" "3\n1 2 3\n4 5 6\n");
        const auto data = read_input(bom_path.string());
        CHECK(data.size() == 3);
        CHECK(data.a().values() == (std::vector<double>{1, 2, 3}));
        CHECK(data.b().values() == (std::vector<double>{4, 5, 6}));
    }

    // Chỉ kiểm tra cấu trúc, không assert giá trị cụ thể để việc sửa
    // file ví dụ không làm test đỏ oan.
    void test_examples_smoke() {
        if (!fs::exists(examples_input_)) {
            throw TestSkipped("không thấy " + examples_input_.string() +
                              " (truyền đường dẫn qua argv[1])");
        }
        const auto data = read_input(examples_input_.string());
        CHECK(data.size() > 0);
        CHECK(data.a().size() == data.size());
        CHECK(data.b().size() == data.size());

        std::vector<double> a, b;
        read_input(examples_input_.string(), a, b);
        CHECK(a.size() == data.size());
        CHECK(b.size() == data.size());
    }

    // ---------- write_result ----------
    // So từng trường số với dung sai thay vì so nguyên chuỗi,
    // để không phụ thuộc định dạng in số của locale.
    void test_write_result() {
        const auto path = dir_ / "result.csv";
        const OutputData output(9, 416.0, 4, sample_stats());
        const std::string header =
            "n,dot_product,threads,runs,min_s,median_s,mean_s,max_s,stddev_s";

        write_result(path.string(), output);
        auto lines = helper::read_lines(path);
        CHECK(lines.size() == 2);
        CHECK(lines[0] == header);

        const auto fields = helper::split_csv(lines[1]);
        CHECK(fields.size() == 9);
        CHECK(fields[0] == "9");
        CHECK_NEAR(std::stod(fields[1]), 416.0);
        CHECK(fields[2] == "4");
        CHECK(fields[3] == "3");
        CHECK_NEAR(std::stod(fields[4]), 0.1);
        CHECK_NEAR(std::stod(fields[5]), 0.2);
        CHECK_NEAR(std::stod(fields[6]), 0.2);
        CHECK_NEAR(std::stod(fields[7]), 0.3);
        CHECK_NEAR(std::stod(fields[8]), 0.1);

        // Lần ghi thứ hai phải giữ dữ liệu cũ, không lặp lại header.
        write_result(path.string(), output);
        lines = helper::read_lines(path);
        CHECK(lines.size() == 3);
        CHECK(lines[0] == header);
        CHECK(lines[1] == lines[2]);
    }

    void test_write_result_bad_path() {
        const OutputData output(1, 1.0, 1, sample_stats());
        const auto bad = dir_ / "khong_ton_tai" / "result.csv";
        CHECK_THROWS(std::runtime_error, write_result(bad.string(), output));
    }
};

} // namespace dotprod::test

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    using namespace dotprod::test;

    try {
        const fs::path examples_input =
            argc > 1 ? fs::path(argv[1]) : fs::path("examples/input.txt");

        TempDirectory temp;
        IoTestSuite suite(temp.path(), examples_input);

        TestRunner runner;
        suite.register_all(runner);
        return runner.run();
    } catch (const std::exception& e) {
        std::cerr << "Không thể khởi tạo kiểm thử I/O: " << e.what() << '\n';
        return 1;
    }
}