#include <cassert>
#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "io.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

// Kiểm tra một tệp sai định dạng phải bị từ chối.
void expect_error(const std::string& path) {
    try {
        (void)read_input(path);
        throw std::logic_error("Bài kiểm tra thất bại: đáng ra phải báo lỗi cho " + path);
    } catch (const std::runtime_error& e) {
        std::cout << "Phát hiện dữ liệu lỗi: " << e.what() << '\n';
    }
}

int main() {
#ifdef _WIN32
    // Hiển thị chính xác thông báo tiếng Việt UTF-8 trên Windows.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        const InputData data = read_input("examples/input.txt");
        assert(data.n == 4);
        assert((data.a == std::vector<double>{1, 2, 3, 4}));
        assert((data.b == std::vector<double>{5, 6, 7, 8}));

        std::cout << "Đọc dữ liệu thành công! n = " << data.n << '\n';
        for (std::size_t i = 0; i < data.n; ++i) {
            std::cout << "A[" << i << "] = " << data.a[i]
                      << ", B[" << i << "] = " << data.b[i] << '\n';
        }

        // Thử cách gọi truyền vectơ qua tham số tham chiếu.
        std::vector<double> a, b;
        read_input("examples/input.txt", a, b);
        assert(a == data.a && b == data.b);

        expect_error("examples/input_thieu.txt");
        expect_error("examples/input_thua.txt");
        expect_error("examples/khong_ton_tai.txt");
        std::cout << "TẤT CẢ BÀI KIỂM TRA ĐỀU ĐẠT.\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Lỗi kiểm tra: " << e.what() << '\n';
        return 1;
    }
}
