# Đóng góp của các thành viên (Contributions)

| Thành viên | Vai trò / Nhiệm vụ chính | Các tệp phụ trách | Chi tiết công việc |
| :--- | :--- | :--- | :--- |
| **Sơn Thái** (`S0n1419`) | Trưởng nhóm / Kiến trúc & Thuật toán | `include/dotprod/dot.hpp`, `include/timer.hpp`, `src/main.cpp`, `CMakeLists.txt` | Thiết kế khung dự án, cài đặt thuật toán tính tích vô hướng tuần tự và song song (OpenMP), đo thời gian chạy, review và merge code. |
| **Nghiêm Hạnh** | Xử lý xuất dữ liệu & Kiểm thử thuật toán | `include/io.hpp`, `tests/test_dot.cpp` | Cài đặt lớp `OutputData` và hàm `write_result()` xuất kết quả ra file CSV; xây dựng bộ unit test toàn diện cho `dot_serial`, `dot_parallel` và `check_same_size`. |
| **Khánh Vân** (`vanartkh`) | Xử lý dữ liệu đầu vào & Kiểm thử I/O | `include/dotprod/io.hpp`, `tests/test_io.cpp`, `CMakeLists.txt` | Xây dựng và hoàn thiện `Vector`, `InputData`, `read_input()`, kiểm thử code, xây dựng unit test cho module I/O, tích hợp CTest. |