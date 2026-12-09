# Công khai sử dụng AI (AI Usage Disclosure)

## 1. Công cụ AI sử dụng
- **Công cụ:** Google Gemini
- **Mục đích sử dụng:** Hỗ trợ viết code C++, xây dựng unit test, hướng dẫn cấu hình CMake/MinGW và thao tác Git.

## 2. Chi tiết các phần mã nguồn có sự hỗ trợ của AI

### Thành viên: Nghiêm Hạnh
1. **File `include/io.hpp` (`OutputData` và `write_result`)**
   - **Nội dung nhờ AI hỗ trợ:** Gợi ý cấu trúc hàm ghi nối tiếp (`std::ios::app`) kết quả tính tích vô hướng, kích thước $n$, số luồng và thống kê thời gian chạy ra file CSV; kiểm tra lỗi mở/ghi file bằng `std::runtime_error`.
   - **Tóm tắt prompt/chat:** Yêu cầu viết hàm `write_result()` tương thích với cấu trúc `OutputData` và namespace `dotprod::io` của nhóm.
   - **Tài liệu đối chiếu & Đánh giá code AI:**
     - *Tài liệu tham chiếu:* [cppreference - std::basic_ofstream](https://en.cppreference.com/w/cpp/io/basic_ofstream), [cppreference - std::setprecision](https://en.cppreference.com/w/cpp/io/manip/setprecision).
     - *Đánh giá:* Code AI sinh ra sử dụng đúng cờ `std::ios::app` để không ghi đè dữ liệu cũ, kiểm tra `file.tellp() == 0` để chỉ ghi dòng tiêu đề CSV một lần duy nhất và xử lý ngoại lệ an toàn. Tuy nhiên cần tự kiểm tra lại kiểu dữ liệu (`std::size_t`, `double`) và header `"timer.hpp"` cho khớp với mã nguồn của nhóm.

2. **File `tests/test_dot.cpp` (Unit tests cho tích vô hướng)**
   - **Nội dung nhờ AI hỗ trợ:** Viết các hàm kiểm thử chẩn đoán (`expect_near`, `expect_no_throw`, `expect_throw_invalid`) thay cho macro `assert` (vì bản build `Release` vô hiệu hóa `assert`), bổ sung các test case biên (rỗng, 1 phần tử, lẻ, số âm/0, $n = 10\,000$) và kiểm tra ném ngoại lệ `std::invalid_argument` khi lệch kích thước vector.
   - **Tóm tắt prompt/chat:** Yêu cầu cải thiện `tests/test_dot.cpp` theo tiêu chí nghiệm thu với `ctest -V`.
   - **Tài liệu đối chiếu & Đánh giá code AI:**
     - *Tài liệu tham chiếu:* [CMake CTest Documentation](https://cmake.org/cmake/help/latest/manual/ctest.1.html), [IEEE 754 Floating-Point Comparison](https://en.cppreference.com/w/cpp/numeric/math/fabs).
     - *Đánh giá:* Việc dùng sai số tương đối `1e-9 * std::max(1.0, std::abs(expected))` là hợp lý vì phép cộng song song (`dot_parallel` dùng OpenMP reduction) có thứ tự cộng khác với tuần tự (`dot_serial`), dễ gây sai số làm tròn dấu phẩy động nếu so sánh bằng `==`.

### Thành viên: Khánh Vân
*(Bổ sung các phần Khánh Vân đã dùng AI cho `include/io.hpp` phần `read_input`, `tests/test_io.cpp` và `CMakeLists.txt` kèm tài liệu đối chiếu như `std::isfinite`, `std::filesystem`)*