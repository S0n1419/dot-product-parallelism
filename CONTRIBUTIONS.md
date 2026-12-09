# Đóng góp của các thành viên (Contributions)

| Thành viên | Vai trò / Nhiệm vụ chính | Các tệp phụ trách | Chi tiết công việc |
| :--- | :--- | :--- | :--- |
| **Sơn Thái** (`S0n1419`) | Trưởng nhóm / Kiến trúc & Thuật toán | `include/dotprod/dot.hpp`, `include/timer.hpp`, `src/main.cpp`, `CMakeLists.txt` | Thiết kế khung dự án, cài đặt thuật toán tính tích vô hướng tuần tự và song song (OpenMP), đo thời gian chạy, review và merge code. |
| **Nghiêm Hạnh** | Xử lý xuất dữ liệu & Kiểm thử thuật toán | `include/io.hpp`, `tests/test_dot.cpp` | Cài đặt lớp `OutputData` và hàm `write_result()` xuất kết quả ra file CSV; xây dựng bộ unit test toàn diện cho `dot_serial`, `dot_parallel` và `check_same_size`. |
| **Khánh Vân** | Xử lý nhập dữ liệu & Kiểm thử I/O | `include/io.hpp`, `tests/test_io.cpp`, `CMakeLists.txt` | Cài đặt lớp `Vector`, `InputData` và hàm `read_input()` đọc/kiểm tra dữ liệu đầu vào; viết unit test cho module I/O và cấu hình CTest. |