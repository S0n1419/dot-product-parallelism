# Công khai sử dụng AI (AI Usage Disclosure)

## 1. Công cụ AI sử dụng
- **Công cụ:** Google Gemini, ChatGPT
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
   - **Tóm tắt prompt/chat:** Cải thiện `tests/test_dot.cpp` theo tiêu chí nghiệm thu với `ctest -V`.
   - **Tài liệu đối chiếu & Đánh giá code AI:**
     - *Tài liệu tham chiếu:* [CMake CTest Documentation](https://cmake.org/cmake/help/latest/manual/ctest.1.html), [IEEE 754 Floating-Point Comparison](https://en.cppreference.com/w/cpp/numeric/math/fabs).
     - *Đánh giá:* Việc dùng sai số tương đối `1e-9 * std::max(1.0, std::abs(expected))` là hợp lý vì phép cộng song song (`dot_parallel` dùng OpenMP reduction) có thứ tự cộng khác với tuần tự (`dot_serial`), dễ gây sai số làm tròn dấu phẩy động nếu so sánh bằng `==`.

### Thành viên: Khánh Vân
**Mục đích sử dụng:** Hỗ trợ xây dựng và tinh chỉnh code C++, tích hợp module I/O, cải thiện chương trình kiểm thử, cấu hình CMake/CTest và phân tích lỗi trong quá trình phát triển.

#### 1. Xây dựng và cải thiện phần đọc dữ liệu đầu vào

- **Tệp:** `include/io.hpp`, `tests/test_io.cpp`.
- **Commit:** [46fb395](https://github.com/S0n1419/dot-product-parallelism/commit/46fb395), [ed64e2e](https://github.com/S0n1419/dot-product-parallelism/commit/ed64e2e) (29/11/2026).
- **Nội dung nhờ AI hỗ trợ:** Xây dựng bản đầu của hàm `read_input()` theo định dạng ba dòng (kích thước `n`, vectơ A và vectơ B); tinh chỉnh cách kiểm tra số lượng phần tử, dữ liệu không hợp lệ và xử lý ngoại lệ.
- **Tóm tắt prompt/chat:** Yêu cầu hỗ trợ viết hàm đọc hai vectơ từ file, kiểm tra dữ liệu thiếu hoặc thừa và xây dựng chương trình đọc thử không cố định giá trị đầu vào.
- **Tài liệu đối chiếu:** [std::getline](https://en.cppreference.com/cpp/string/basic_string/getline), [std::istringstream](https://en.cppreference.com/cpp/io/basic_istringstream).
- **Đánh giá:** Sử dụng `std::getline` phù hợp với định dạng dữ liệu theo dòng; `std::istringstream` hỗ trợ tách các phần tử và kiểm tra dữ liệu thừa. Code được tích hợp, biên dịch và chạy thử trên Windows. Hạn chế của chương trình kiểm tra ban đầu là chỉ hiển thị dữ liệu đọc được, chưa tự động so sánh kết quả mong đợi.

#### 2. Tích hợp và hoàn thiện module I/O

- **Tệp:** `include/io.hpp` (sau này chuyển thành `include/dotprod/io.hpp`).
- **Commit:** [8ebb371](https://github.com/S0n1419/dot-product-parallelism/commit/8ebb371) (30/11/2026), nhánh `feature/io`.
- **Nội dung nhờ AI hỗ trợ:** Đối chiếu hai phiên bản `io.hpp` để tích hợp `Vector`, `InputData`, các hàm hỗ trợ trong `namespace detail` và hai overload của `read_input()` theo yêu cầu và code mẫu của Thái Sơn. Giữ nguyên phần `OutputData` và `write_result()` của Nghiêm Hạnh; điều chỉnh cách gọi hàm kiểm tra cho phù hợp với giao diện mới (`size()`, `a()`, `b()`).
- **Tóm tắt prompt/chat:** Cung cấp hai file mã nguồn của Thái Sơn và Nghiêm Hạnh, yêu cầu xác định phần còn thiếu, hỗ trợ ghép code và kiểm tra tính tương thích giữa các thành phần.
- **Tài liệu đối chiếu:** [std::isfinite](https://en.cppreference.com/cpp/numeric/math/isfinite), [std::move](https://en.cppreference.com/cpp/utility/move).
- **Đánh giá:** `Vector::parse()` kiểm tra số phần tử và loại giá trị không hữu hạn; `InputData` đảm bảo hai vectơ cùng kích thước và không rỗng. Overload trả dữ liệu qua hai `std::vector<double>` giúp duy trì tương thích với giao diện cũ. Đã kiểm tra biên dịch cùng `timer.hpp` và đọc thử thành công với `n = 7` trước khi commit.

#### 3. Cải thiện unit test I/O và tích hợp CTest

- **Tệp:** `tests/test_io.cpp`, `CMakeLists.txt`.
- **Commit:** [e879c32](https://github.com/S0n1419/dot-product-parallelism/commit/e879c32) (01/12/2026), nhánh `feature/test_io`, [PR #9](https://github.com/S0n1419/dot-product-parallelism/pull/9).
- **Nội dung nhờ AI hỗ trợ:** Xây dựng bản nháp và tinh chỉnh bộ unit test theo yêu cầu của nhóm, sử dụng macro `CHECK` thay cho `assert`, tổ chức các nhóm kiểm thử và tạo file tạm bằng `std::filesystem`. Hỗ trợ cấu hình CMake, CTest và xử lý môi trường biên dịch MinGW trên Windows.
- **Tóm tắt prompt/chat:** Cải thiện chương trình kiểm thử I/O để tự động kiểm tra dữ liệu mẫu, overload tương thích, các trường hợp ngoại lệ, UTF-8 BOM, các lớp dữ liệu và chức năng ghi nối tiếp CSV.
- **Các nội dung kiểm thử chính:**
  - Đọc `examples/input.txt`, kiểm tra `n = 9`, từng phần tử của hai vectơ và tích vô hướng bằng `416`; đối chiếu kết quả giữa hai overload `read_input()`.
  - Kiểm tra file không tồn tại, file rỗng, `n` không dương, vectơ thiếu/thừa phần tử, dòng thừa, NaN/Inf và file có UTF-8 BOM.
  - Kiểm tra trực tiếp `Vector::parse()` và `InputData`, kiểm tra header và dữ liệu CSV sau hai lần gọi `write_result()`.
- **Tài liệu đối chiếu:** [assert](https://en.cppreference.com/cpp/error/assert), [std::filesystem::temp_directory_path](https://en.cppreference.com/cpp/filesystem/temp_directory_path), [CMake add_test](https://cmake.org/cmake/help/latest/command/add_test.html), [WORKING_DIRECTORY](https://cmake.org/cmake/help/latest/prop_test/WORKING_DIRECTORY.html).
- **Đánh giá:** Macro `CHECK` phù hợp với bản build Release vì `assert` có thể bị vô hiệu hóa bởi `NDEBUG`. Dữ liệu kỳ vọng được cố định theo yêu cầu kiểm thử, không giới hạn đầu vào của chương trình chính. File tạm giúp tránh thêm các file dữ liệu lỗi vào repository. Thiết lập `WORKING_DIRECTORY` về thư mục nguồn giúp CTest tìm đúng `examples/input.txt` khi chạy từ thư mục build.
- **Kết quả kiểm thử:** Build Release thành công trên Windows với GCC và OpenMP. `test_dot` pass; các nhóm kiểm thử đọc dữ liệu, overload, dữ liệu lỗi, BOM, `Vector` và `InputData` đều pass. Riêng kiểm thử ghi nối tiếp CSV phát hiện lỗi lặp header.

#### 4. Phân tích lỗi ghi nối tiếp CSV

- **Tệp liên quan:** `tests/test_io.cpp`, `include/dotprod/io.hpp`.
- **Nội dung nhờ AI hỗ trợ:** Phân tích log CTest bị fail tại `CHECK(lines.size() == 3)`; bổ sung lệnh in nội dung CSV để kiểm tra nguyên nhân và tham khảo cách xử lý vị trí con trỏ ghi file.
- **Tóm tắt prompt/chat:** Cung cấp kết quả kiểm thử trên Windows, giải thích lỗi khi file CSV có bốn dòng thay vì ba dòng sau hai lần gọi `write_result()`.
- **Tài liệu đối chiếu:** [std::ios_base::openmode](https://en.cppreference.com/cpp/io/ios_base/openmode), [tellp](https://en.cppreference.com/cpp/io/basic_ostream/tellp), [seekp](https://en.cppreference.com/cpp/io/basic_ostream/seekp).
- **Đánh giá:** Chế độ `std::ios::app` đảm bảo ghi nối tiếp nhưng không nhất thiết đưa vị trí con trỏ ghi về cuối ngay khi mở file. Điều kiện `file.tellp() == 0` được nghi ngờ khiến header bị ghi lại; AI gợi ý dùng `file.seekp(0, std::ios::end)` trước khi kiểm tra. Kết quả thực tế xác nhận file có hai header và hai dòng dữ liệu; chưa đo trực tiếp giá trị `tellp()` để khẳng định nguyên nhân tại thời điểm đó.
- **Kết quả xử lý:** Giữ nguyên điều kiện kiểm thử và báo lỗi cho nhóm. Thái Sơn thực hiện sửa lỗi và cập nhật test trong commit [66394bc](https://github.com/S0n1419/dot-product-parallelism/commit/66394bc) (07/12/2026); PR #9 sau đó được merge vào `main`. 

Các nội dung có AI hỗ trợ được đối chiếu với yêu cầu của nhóm, tích hợp và kiểm thử trên máy cá nhân trong phạm vi nêu trên. Thành viên trực tiếp thực hiện các thao tác Git, kiểm tra kết quả và báo lỗi. 

