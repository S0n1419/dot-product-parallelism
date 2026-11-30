
#include <iostream>
#include <exception>
#include "io.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    try {
        // Đọc kích thước n và hai vectơ từ file input.txt.
        dotprod::model::InputData data =
            dotprod::io::read_input("input.txt");

        // Hiển thị dữ liệu đã đọc để kiểm tra.
        std::cout << "Đọc dữ liệu thành công!\n";
        std::cout << "n = " << data.size() << '\n';

        std::cout << "Vectơ A: ";
        for (double x : data.a()) {
            std::cout << x << ' ';
        }
        std::cout << '\n';

        std::cout << "Vectơ B: ";
        for (double x : data.b()) {
            std::cout << x << ' ';
        }
        std::cout << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << "Lỗi đọc dữ liệu: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
