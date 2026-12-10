# Nhật ký sử dụng AI và lịch sử phát triển

## Phạm vi và cách đọc

Tài liệu tổng hợp lịch sử commit có thể truy cập từ nhánh `main` tại commit `c78af08`, cùng thông tin từ các bản khai AI trên nhánh `docs/van-ai-usage` và `docs/ai-usage-contributions`.

**Giả định lập tài liệu:** theo yêu cầu tổng hợp, các công việc dưới đây được coi là có sử dụng AI. Đây là giả định phục vụ soạn thảo, **không phải bằng chứng** rằng từng commit hoặc từng dòng mã thực sự do AI hỗ trợ. Các commit merge chỉ thể hiện thao tác tích hợp, không chứng minh AI được sử dụng để merge. 

- Ngày và tác giả ở bảng cuối lấy từ metadata Git; ngày commit không nhất thiết là ngày dùng AI. Một số timestamp Git nằm sau ngày 29/11/2026, cần kiểm tra lại đồng hồ và múi giờ trước khi sử dụng như ngày thực tế.
- Các prompt bên dưới là **tóm tắt mục đích cần người sử dụng xác nhận**, không phải bản chép lại hội thoại. Không tự suy ra công cụ, mô hình, ngày dùng, kết quả kiểm thử hoặc người dùng AI từ metadata commit.
- Tên người ở các mục là tác giả commit hoặc người được nhắc trong bản khai hiện có; cần xác nhận ai trực tiếp sử dụng AI cho từng công việc.
- `include/io.hpp`, `include/dot.hpp`, `include/timer.hpp` là đường dẫn ở một số phiên bản cũ; các header tương ứng trên `main` hiện nằm trong `include/dotprod/`.

## Nguyên tắc sử dụng và trách nhiệm

1. Mỗi thành viên phải đọc, hiểu và bảo vệ được mọi dòng mã mình tiếp nhận, bao gồm cả mã AI gợi ý. Người đưa mã vào dự án chịu trách nhiệm cuối cùng.
2. Mã phải được kiểm thử và đo đạc phù hợp; rà soát race condition, deadlock, sai số số thực và rò rỉ tài nguyên. Ghi rõ phương pháp, phạm vi và kết quả, không coi một lần chạy thành công là bằng chứng không còn lỗi.
3. Nếu AI dẫn nguồn thuật toán hoặc mã, kiểm tra nguồn gốc, giấy phép và điều kiện sử dụng trước khi tiếp nhận. Việc tham khảo tài liệu API không tự chứng minh bản quyền của một đoạn mã.
4. Không đưa dữ liệu cá nhân, khóa truy cập, mã nguồn riêng tư hoặc đề chưa công bố lên dịch vụ AI công cộng. Chỉ dùng dữ liệu giả lập hoặc nội dung đã được phép chia sẻ.
5. Mục chưa có bằng chứng phải ghi **chưa xác nhận**; không điền kết quả kiểm thử, mô hình hoặc ngày sử dụng bằng suy đoán.

## Lịch sử sử dụng AI theo nhóm công việc

### 1. Tích vô hướng song song bằng OpenMP

- **Thời gian:** Chưa xác nhận ngày dùng AI; commit liên quan: `dcc30b9`.
- **Người sử dụng:** Chưa xác nhận; tác giả commit Git là S0n1419.
- **Công cụ/mô hình:** Chưa xác nhận.
- **Mục đích:** Tính tích vô hướng của hai vectơ bằng OpenMP.
- **Prompt hoặc tóm tắt prompt:** Giả định: yêu cầu gợi ý cách tính tích vô hướng song song; cần người sử dụng đối chiếu hội thoại.
- **Kết quả:** Giả định có gợi ý sử dụng vòng lặp song song và phép cộng giảm `reduction`.
- **Phần đã sử dụng:** Thuật toán liên quan trong `include/dotprod/dot.hpp` trên `main`; phần nào thực sự từ AI chưa xác nhận.
- **Chỉnh sửa của nhóm:** Mã hiện tại dùng `reduction(+:s)` và `schedule(static)`; kiểm tra kích thước được thêm ở giai đoạn sau. Chưa xác nhận ranh giới giữa gợi ý AI và chỉnh sửa thủ công.
- **Kiểm chứng:** Cần chạy test nhiều số luồng, so sánh với tuần tự và rà soát race/deadlock. Mã hiện tại chỉ đọc đầu vào trong vòng lặp và dùng reduction cho tổng; đây là quan sát mã, không thay thế kiểm chứng thực nghiệm.
- **Commit/issue liên quan:** [`dcc30b9`](https://github.com/S0n1419/dot-product-parallelism/commit/dcc30b9), [`104a7ab`](https://github.com/S0n1419/dot-product-parallelism/commit/104a7ab).

### 2. Khung đọc dữ liệu, đo thời gian và phiên bản tuần tự

- **Thời gian:** Chưa xác nhận ngày dùng AI; commit liên quan: `73ba96d`, `e674685`, `20d5c64`.
- **Người sử dụng:** Chưa xác nhận; tác giả commit Git là S0n1419.
- **Công cụ/mô hình:** Chưa xác nhận.
- **Mục đích:** Tạo module ban đầu cho đọc/kiểm tra dữ liệu và đo thời gian; bổ sung phép tính tuần tự làm cơ sở so sánh.
- **Prompt hoặc tóm tắt prompt:** Giả định: yêu cầu xây dựng các thành phần C++ cơ bản và hàm tích vô hướng tuần tự.
- **Kết quả:** Giả định có gợi ý tổ chức header, vòng lặp tuần tự và cách đo thời gian.
- **Phần đã sử dụng:** Các thành phần liên quan trong lịch sử `io.hpp`, `timer.hpp`, `dot.hpp` và test; phần AI thực sự đề xuất chưa xác nhận.
- **Chỉnh sửa của nhóm:** Các module được mở rộng và di chuyển trong những commit sau; cần người thực hiện mô tả chi tiết.
- **Kiểm chứng:** Cần ghi test, môi trường và số liệu đo thực tế; kiểm tra kết quả tuần tự với dữ liệu có đáp án đã biết.
- **Commit/issue liên quan:** [`73ba96d`](https://github.com/S0n1419/dot-product-parallelism/commit/73ba96d), [`e674685`](https://github.com/S0n1419/dot-product-parallelism/commit/e674685), [`20d5c64`](https://github.com/S0n1419/dot-product-parallelism/commit/20d5c64).

### 3. Đọc và kiểm tra dữ liệu đầu vào

- **Thời gian:** Giai đoạn 29/11/2026.
- **Người sử dụng:** Khánh Vân (`vanartkh`).
- **Công cụ/mô hình:** ChatGPT..
- **Mục đích:** Xây dựng hàm đọc kích thước `n` và hai vectơ từ tệp, kiểm tra dữ liệu đầu vào và xử lý ngoại lệ.
- **Prompt hoặc tóm tắt prompt:** Hỗ trợ triển khai `read_input()` theo định dạng ba dòng; kiểm tra dữ liệu thiếu, thừa hoặc không hợp lệ; đơn giản hóa chương trình kiểm tra để đọc trực tiếp từ tệp thay vì cố định dữ liệu trong mã nguồn.
- **Kết quả:** Bản nháp hàm đọc dữ liệu và chương trình kiểm tra, hướng dẫn biên dịch C++17 và xử lý hiển thị tiếng Việt trên Windows.
- **Phần đã sử dụng:** Mã đọc tệp, tách phần tử, kiểm tra dữ liệu và xử lý ngoại lệ trong `include/io.hpp`; chương trình đọc thử trong `tests/test_io.cpp`.
- **Chỉnh sửa của nhóm:** Khánh Vân tích hợp mã, điều chỉnh chương trình kiểm tra chỉ sử dụng một tệp `input.txt`, loại bỏ các tệp ví dụ lỗi dư thừa ở giai đoạn này và cập nhật mã trên nhánh `feature/van-read-input`.
- **Kiểm chứng:** Đã biên dịch bằng `g++ -std=c++17 -Iinclude tests/test_io.cpp -o test_io.exe` và chạy đọc thử trên Windows. Chương trình kiểm tra ban đầu chủ yếu in dữ liệu để đối chiếu thủ công, chưa tự động xác nhận kết quả; hạn chế này được xử lý tại mục 9. Chưa có bằng chứng kiểm tra tài nguyên chuyên sâu.
- **Nguồn và điều kiện sử dụng:** [`std::getline`](https://en.cppreference.com/w/cpp/string/basic_string/getline), [`std::istringstream`](https://en.cppreference.com/w/cpp/io/basic_istringstream). Đọc theo dòng phù hợp với định dạng đầu vào; stream hỗ trợ tách và kiểm tra phần tử. Đây là tài liệu đối chiếu API, không phải bằng chứng về nguồn gốc hoặc giấy phép của mã AI gợi ý.
- **Commit/issue liên quan:** [`46fb395`](https://github.com/S0n1419/dot-product-parallelism/commit/46fb395), [`ed64e2e`](https://github.com/S0n1419/dot-product-parallelism/commit/ed64e2e), [PR #5](https://github.com/S0n1419/dot-product-parallelism/pull/5).

### 4. Ghi kết quả CSV

- **Thời gian:** 29/11/2026 – 30/11/2026.
- **Người sử dụng:** Nghiêm Hạnh.
- **Công cụ/mô hình:** Google Gemini.
- **Mục đích:** Xây dựng hàm `write_result()` ghi nối tiếp kết quả tích vô hướng ra tệp, sau đó cập nhật lớp `OutputData` và `write_result()` xuất CSV tương thích với cấu trúc và namespace của nhóm.
- **Prompt hoặc tóm tắt prompt:** Yêu cầu hỗ trợ tạo nhánh Git, ghép hàm `write_result()` vào cuối `include/io.hpp` của Khánh Vân, viết chương trình chạy thử `test_write.cpp`, và tách phần `OutputData` cùng `write_result()` từ bản mẫu của trưởng nhóm để đẩy lên nhánh chung `feature/io`.
- **Kết quả:** Bản nháp hàm `write_result()` dùng `std::ios::app` và `std::setprecision(6)`, mã nguồn chạy thử `test_write.cpp`, cùng phần trích xuất `OutputData` và `write_result()` ghi CSV trong `namespace dotprod::io`.
- **Phần đã sử dụng:** Hàm `write_result()` ban đầu trên nhánh `feature/hanh-write-result` (`23835a8`); lớp `OutputData` và `write_result()` trích từ bản mẫu của trưởng nhóm trên nhánh `feature/io` (`f4f2b9e`).
- **Chỉnh sửa của nhóm:** Nghiêm Hạnh đồng bộ kiểu dữ liệu (`std::size_t`, `double`), bổ sung `<iomanip>` và kiểm tra lỗi `std::runtime_error` khi tích hợp vào `include/io.hpp`. Phiên bản ban đầu dùng `file.tellp() == std::streampos(0)` để quyết định ghi header; sau khi Khánh Vân phát hiện lỗi lặp header CSV, Thái Sơn sửa lại dùng `std::filesystem::file_size()` tại commit `66394bc`.
- **Kiểm chứng:** Ở giai đoạn đầu có chuẩn bị tệp chạy thử `test_write.cpp` để kiểm tra ghi tệp cục bộ nhưng chưa lưu lại log kết quả chạy. Chưa có bằng chứng kiểm tra rò rỉ tài nguyên chuyên sâu.
- **Nguồn và điều kiện sử dụng:** [`std::basic_ofstream`](https://en.cppreference.com/w/cpp/io/basic_ofstream), [`std::setprecision`](https://en.cppreference.com/w/cpp/io/manip/setprecision). Cờ `std::ios::app` dùng để ghi nối tiếp không ghi đè dữ liệu cũ; `std::fixed` và `std::setprecision(6)` định dạng số thực. Đây là tài liệu đối chiếu API, không phải bằng chứng bản quyền của mã AI gợi ý.
- **Commit/issue liên quan:** [`23835a8`](https://github.com/S0n1419/dot-product-parallelism/commit/23835a8), [`f4f2b9e`](https://github.com/S0n1419/dot-product-parallelism/commit/f4f2b9e), [`66394bc`](https://github.com/S0n1419/dot-product-parallelism/commit/66394bc), [PR #4](https://github.com/S0n1419/dot-product-parallelism/pull/4), [PR #7](https://github.com/S0n1419/dot-product-parallelism/pull/7).

### 5. Timer và thống kê benchmark

- **Thời gian:** Chưa xác nhận ngày dùng AI; commit liên quan: `76b70af`.
- **Người sử dụng:** Chưa xác nhận; tác giả commit Git là S0n1419.
- **Công cụ/mô hình:** Chưa xác nhận.
- **Mục đích:** Đo thời gian, chạy lặp và tổng hợp thống kê benchmark.
- **Prompt hoặc tóm tắt prompt:** Giả định: yêu cầu gợi ý bộ đếm thời gian và cách tính thống kê từ nhiều lần đo.
- **Kết quả:** Giả định có đề xuất về timer, warm-up và thống kê; cần đối chiếu hội thoại.
- **Phần đã sử dụng:** Thành phần liên quan trong `include/dotprod/timer.hpp`; phần tiếp nhận từ AI chưa xác nhận.
- **Chỉnh sửa của nhóm:** Cần xác nhận những thay đổi do thành viên thực hiện và lý do.
- **Kiểm chứng:** Cần test thống kê với dữ liệu biết trước; ghi môi trường, cách đo, số lần warm-up/lặp và kết quả. Không suy luận hiệu năng từ mã đo mà chưa chạy.
- **Commit/issue liên quan:** [`76b70af`](https://github.com/S0n1419/dot-product-parallelism/commit/76b70af), PR #3.

### 6. Tích hợp các phiên bản I/O và sửa lỗi

- **Thời gian:** 30/11/2026 (giai đoạn tích hợp trên nhánh `feature/io`).
- **Người sử dụng:** Khánh Vân.
- **Công cụ/mô hình:** ChatGPT.
- **Mục đích:** Tích hợp phần đọc dữ liệu theo thiết kế hướng đối tượng của Thái Sơn, giữ nguyên phần ghi kết quả của Nghiêm Hạnh.
- **Prompt hoặc tóm tắt prompt:** Đối chiếu hai phiên bản `io.hpp` do Sơn và Hạnh cung cấp, xác định phần còn thiếu, ghép mã và kiểm tra giao diện mới.
- **Kết quả:** Bản `io.hpp` tích hợp theo mã mẫu của Sơn và hướng dẫn kiểm tra tương thích với `timer.hpp`.
- **Phần đã sử dụng:** Các lớp `Vector`, `InputData`, `namespace detail`, hai overload `read_input()` và các thư viện cần thiết được lấy từ mã mẫu Sơn cung cấp; AI hỗ trợ đối chiếu và ghép, không phải tác giả thiết kế các lớp này. Phần `OutputData` và `write_result()` của Hạnh được giữ nguyên.
- **Chỉnh sửa của nhóm:** Khánh Vân tích hợp vào nhánh chung, kiểm tra `git diff`, điều chỉnh cách gọi hàm kiểm tra theo giao diện `size()`, `a()`, `b()` và commit riêng `include/io.hpp`. Chưa xác nhận chi tiết sử dụng AI ở commit `6a4b99c` của Sơn.
- **Kiểm chứng:** Trên Windows, kiểm tra cú pháp bằng `g++ -std=c++17 -fopenmp -Iinclude -x c++ - -fsyntax-only` với chương trình tạm include `io.hpp`; biên dịch và chạy chương trình đọc thử thành công. Log: `n = 7`, `A: 1 2 4 4 9 10 10`, `B: 2 4 5 6 8 7 8`. Đây là kiểm tra đọc dữ liệu hợp lệ, không phải kiểm thử toàn bộ module.
- **Nguồn và điều kiện sử dụng:** [`std::isfinite`](https://en.cppreference.com/w/cpp/numeric/math/isfinite), [`std::move`](https://en.cppreference.com/w/cpp/utility/move). `Vector::parse()` kiểm tra số phần tử và giá trị hữu hạn; `InputData` kiểm tra kích thước và tính không rỗng; overload tương thích chuyển dữ liệu ra hai `std::vector<double>`. 
- **Commit/issue liên quan:** [`8ebb371`](https://github.com/S0n1419/dot-product-parallelism/commit/8ebb371), [`6a4b99c`](https://github.com/S0n1419/dot-product-parallelism/commit/6a4b99c) (bối cảnh tích hợp), [PR #7](https://github.com/S0n1419/dot-product-parallelism/pull/7).

### 7. Tổ chức lại header và kiểm tra kích thước

- **Thời gian:** Chưa xác nhận ngày dùng AI; commit liên quan: `f5d5768`, `104a7ab`.
- **Người sử dụng:** Chưa xác nhận; tác giả commit Git là S0n1419.
- **Công cụ/mô hình:** Chưa xác nhận.
- **Mục đích:** Tổ chức header dưới `include/dotprod/` và phát hiện hai vectơ khác kích thước trước khi tính.
- **Prompt hoặc tóm tắt prompt:** Giả định: yêu cầu đề xuất cấu trúc header và cách xử lý kích thước không khớp.
- **Kết quả:** Giả định có hướng dẫn tổ chức include và kiểm tra kích thước; cần xác nhận.
- **Phần đã sử dụng:** Cấu trúc header và `check_same_size()` hiện có; chưa xác nhận phần AI đề xuất.
- **Chỉnh sửa của nhóm:** Trên `main`, kiểm tra kích thước được gọi trước vùng OpenMP. Cần xác nhận các thay đổi cụ thể do nhóm thực hiện.
- **Kiểm chứng:** Chạy test kích thước bằng nhau, khác nhau và rỗng; xác nhận ngoại lệ được phát sinh trước vùng song song. Cần lưu kết quả thực tế.
- **Commit/issue liên quan:** [`f5d5768`](https://github.com/S0n1419/dot-product-parallelism/commit/f5d5768), [`104a7ab`](https://github.com/S0n1419/dot-product-parallelism/commit/104a7ab).

### 8. Kiểm thử tích vô hướng

- **Thời gian:** 01/12/2026.
- **Người sử dụng:** Nghiêm Hạnh.
- **Công cụ/mô hình:** Google Gemini.
- **Mục đích:** Nâng cấp `tests/test_dot.cpp` cho `dot_serial`, `dot_parallel` và `check_same_size()` theo tiêu chí nghiệm thu, đồng thời xử lý lỗi thiếu trình biên dịch CMake/MinGW trên Windows.
- **Prompt hoặc tóm tắt prompt:** Chuyển yêu cầu cải thiện `tests/test_dot.cpp` từ trưởng nhóm (thay `assert` bằng helper in `[PASS]`/`[FAIL]` để chạy được ở bản `Release`, thêm các trường hợp biên, so sánh dung sai tương đối và kiểm tra ngoại lệ `std::invalid_argument`), yêu cầu chỉ thực hiện phần của Hạnh, và hỏi cách sửa lỗi `CMAKE_CXX_COMPILER not set` để chạy `ctest -V` trên máy cá nhân.
- **Kết quả:** Bản mã nguồn `tests/test_dot.cpp` gồm 3 hàm helper (`expect_near`, `expect_no_throw`, `expect_throw_invalid`) và 8 nhóm test case; hướng dẫn cài bộ biên dịch WinLibs (`winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT`), build bằng CMake (`MinGW Makefiles`) và chạy `ctest --test-dir build -V`.
- **Phần đã sử dụng:** Toàn bộ các hàm helper và 8 nhóm test case (1M phần tử, rỗng, 1 phần tử, kích thước lẻ, số âm/0, `n = 10000` xác định, kiểm tra cùng kích thước và lệch kích thước `3 vs 2`, `0 vs 1`) trong `tests/test_dot.cpp`; lệnh cài đặt công cụ và đổi tên nhánh sang `feature/test_dot`.
- **Chỉnh sửa của nhóm:** Nghiêm Hạnh cập nhật `tests/test_dot.cpp`, giữ nguyên `#include "dotprod/dot.hpp"` không dùng namespace, dọn thư mục `build` trước khi commit và mở PR #8.
- **Kiểm chứng:** Test dùng dung sai tương đối `1e-9 * std::max(1.0, std::abs(expected))` để so sánh `dot_parallel` với `dot_serial`. Đã cài đặt môi trường biên dịch trên Windows để build và chạy `ctest --test-dir build -V`, nhưng chưa lưu lại log đầu ra chi tiết và số luồng OpenMP cụ thể của lần chạy.
- **Nguồn và điều kiện sử dụng:** [`CMake CTest Documentation`](https://cmake.org/cmake/help/latest/manual/ctest.1.html), [`std::abs` / `std::fabs`](https://en.cppreference.com/w/cpp/numeric/math/fabs). So sánh bằng dung sai tương đối là cần thiết vì OpenMP reduction thay đổi thứ tự cộng dấu phẩy động so với tuần tự. Đây là tài liệu đối chiếu kỹ thuật.
- **Commit/issue liên quan:** [`40983b2`](https://github.com/S0n1419/dot-product-parallelism/commit/40983b2), [PR #8](https://github.com/S0n1419/dot-product-parallelism/pull/8).

### 9. Kiểm thử I/O, CTest và phân tích lỗi CSV

- **Thời gian:** 01/12/2026.
- **Người sử dụng:** Khánh Vân đối với phần kiểm thử và phân tích lỗi..
- **Công cụ/mô hình:** ChatGPT.
- **Mục đích:** Tự động kiểm thử module I/O, tích hợp CTest và phát hiện lỗi ghi nối tiếp CSV.
- **Prompt hoặc tóm tắt prompt:** Cải thiện `tests/test_io.cpp` theo yêu cầu của Sơn: dùng macro `CHECK`, kiểm tra `examples/input.txt`, overload, đầu vào lỗi, BOM, `Vector`, `InputData` và ghi CSV hai lần; cấu hình CMake và phân tích log khi test thất bại.
- **Kết quả:** Bản nháp bộ unit test, cấu hình CTest, hướng dẫn xử lý môi trường CMake/MinGW và gợi ý in nội dung CSV để xác minh lỗi.
- **Phần đã sử dụng:** Macro `CHECK`, các hàm kiểm thử, tệp tạm tạo bằng `std::filesystem`, cấu hình `add_test` và `WORKING_DIRECTORY` trong `CMakeLists.txt`; đoạn in các dòng CSV phục vụ chẩn đoán. Đề xuất `seekp()` chỉ dùng để thảo luận hướng sửa, không được Khánh Vân đưa vào mã nguồn chính.
- **Chỉnh sửa của nhóm:** Khánh Vân tích hợp bản test theo cấu trúc header `include/dotprod/`, chạy kiểm thử trên máy cá nhân, giữ nguyên điều kiện `CHECK(lines.size() == 3)` và báo lỗi cho nhóm. Sau đó Sơn sửa `write_result()` bằng kiểm tra kích thước tệp (`std::filesystem::file_size()`, theo bản tổng hợp mã hiện tại) và cập nhật test ở commit `66394bc`.
- **Kiểm chứng:** Windows, GCC 16.2.0, CMake/CTest 4.5.1, OpenMP 5.2; build Release với generator `MinGW Makefiles` thành công.
  - Lệnh: `cmake -S . -B build/test-io -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release`, `cmake --build build/test-io`, `ctest --test-dir build/test-io -V`.
  - `dot`: PASS. Các nhóm đọc dữ liệu (`n = 9`, hai vectơ và tích vô hướng `416` tại `e879c32`), overload, dữ liệu lỗi, BOM, `Vector` và `InputData`: PASS. Mẫu `n = 9` là dữ liệu lịch sử, không phải mẫu `n = 200` trên `main` tại thời điểm tổng hợp.
  - `io`: FAIL ở kiểm tra ghi nối tiếp, tổng kết CTest `50% tests passed, 1 tests failed out of 2`. Chạy lại bằng `ctest --test-dir build/test-io -R "^io$" -V` xác nhận CSV có 4 dòng (hai header và hai dòng dữ liệu) thay vì 3. Nguyên nhân nghi ngờ là `tellp()` ngay sau khi mở với `std::ios::app`; chưa đo trực tiếp giá trị `tellp()` khi xảy ra lỗi.
  - Chưa có log trên máy Khánh Vân về kiểm thử sau commit sửa lỗi, thử thay đổi dữ liệu mẫu để xác nhận test fail, hoặc kiểm tra rò rỉ tài nguyên bằng công cụ chuyên dụng. Không kết luận toàn bộ test cuối cùng đã PASS.
- **Nguồn và điều kiện sử dụng:** [`assert`](https://en.cppreference.com/w/cpp/error/assert), [`temp_directory_path`](https://en.cppreference.com/w/cpp/filesystem/temp_directory_path), [`add_test`](https://cmake.org/cmake/help/latest/command/add_test.html), [`WORKING_DIRECTORY`](https://cmake.org/cmake/help/latest/prop_test/WORKING_DIRECTORY.html), [`openmode`](https://en.cppreference.com/w/cpp/io/ios_base/openmode), [`tellp`](https://en.cppreference.com/w/cpp/io/basic_ostream/tellp), [`seekp`](https://en.cppreference.com/w/cpp/io/basic_ostream/seekp). `CHECK` tránh việc `assert` bị vô hiệu hóa bởi `NDEBUG`; tệp tạm tránh thêm fixture lỗi vào repo; working directory giúp CTest tìm đúng tệp mẫu; `app` bảo đảm ghi nối tiếp nhưng không bảo đảm vị trí ghi ban đầu ở cuối tệp. Các nguồn là tài liệu đối chiếu kỹ thuật.
- **Commit/issue liên quan:** [`e879c32`](https://github.com/S0n1419/dot-product-parallelism/commit/e879c32), [`66394bc`](https://github.com/S0n1419/dot-product-parallelism/commit/66394bc), [PR #9](https://github.com/S0n1419/dot-product-parallelism/pull/9).

### 10. Chương trình benchmark và hướng dẫn tái lập

- **Thời gian:** Chưa xác nhận ngày dùng AI; commit liên quan: `fa25e66`, `c78af08`, và cập nhật README `8e13391`.
- **Người sử dụng:** Chưa xác nhận; tác giả commit Git là S0n1419.
- **Công cụ/mô hình:** Chưa xác nhận.
- **Mục đích:** Hoàn thiện chương trình benchmark, cấu hình build và tài liệu tái lập.
- **Prompt hoặc tóm tắt prompt:** Giả định: yêu cầu hướng dẫn đo tuần tự/song song, trình bày kết quả và viết hướng dẫn build/test.
- **Kết quả:** Giả định AI gợi ý quy trình benchmark, trình bày báo cáo và tài liệu; cần đối chiếu hội thoại.
- **Phần đã sử dụng:** Các phần liên quan trong `src/main.cpp`, `CMakeLists.txt` và `README.md`; phần thực sự tiếp nhận từ AI chưa xác nhận.
- **Chỉnh sửa của nhóm:** Chương trình hiện ghi báo cáo văn bản và ghi đè `result.txt` mặc định; khác với hàm `write_result()` ghi CSV nối tiếp. Cần xác nhận các sửa đổi cụ thể của nhóm.
- **Kiểm chứng:** Mã hiện chạy warm-up một lần, đo lặp 50 hoặc 5 lần tùy kích thước, so sánh song song/tuần tự theo dung sai và báo cáo trung vị, speedup, hiệu quả. Đây là mô tả mã, không phải kết quả chạy. Cần ghi máy, compiler, cấu hình, số luồng, input và số đo thực tế.
- **Commit/issue liên quan:** [`8e13391`](https://github.com/S0n1419/dot-product-parallelism/commit/8e13391), [`fa25e66`](https://github.com/S0n1419/dot-product-parallelism/commit/fa25e66), [`c78af08`](https://github.com/S0n1419/dot-product-parallelism/commit/c78af08), [PR #10](https://github.com/S0n1419/dot-product-parallelism/pull/10).

### 11. Tạo và bổ sung tài liệu công khai AI, đóng góp

- **Thời gian:** 09/12/2026 (Nghiêm Hạnh tạo bản đầu), 09/12/2026 – 10/12/2026 (Khánh Vân cập nhật), 10/12/2026 (Nghiêm Hạnh bổ sung chi tiết).
- **Người sử dụng:** Nghiêm Hạnh (bản đầu và phần bổ sung cá nhân); Khánh Vân (phần khai báo cá nhân).
- **Công cụ/mô hình:** Google Gemini (Nghiêm Hạnh); ChatGPT, Gemini (Khánh Vân).
- **Mục đích:** Khởi tạo và tổng hợp lịch sử sử dụng AI, đóng góp cá nhân, tài liệu đối chiếu và bằng chứng kiểm thử.
- **Prompt hoặc tóm tắt prompt:** Nghiêm Hạnh yêu cầu hướng dẫn tra cứu `git log --stat`, soạn bản khung `AI_USAGE.md` và `CONTRIBUTIONS.md` ban đầu, sau đó đối chiếu lịch sử trao đổi để bổ sung chi tiết các mục cá nhân (mục 4, 8, 11). Khánh Vân đối chiếu lịch sử trao đổi và commit Git để cập nhật phần cá nhân.
- **Kết quả:** Bản khung đầu tiên của `AI_USAGE.md` và `CONTRIBUTIONS.md` (`ef8e6b3`), bản cập nhật phần Khánh Vân (`e46d083`), và bản bổ sung chi tiết phần Nghiêm Hạnh.
- **Phần đã sử dụng:** Khung Markdown, nội dung khai báo AI chi tiết theo từng công việc, các liên kết commit và tài liệu tham khảo kỹ thuật trong hai tệp Markdown.
- **Chỉnh sửa của nhóm:** Nghiêm Hạnh tạo nhánh `docs/ai-usage-contributions` đẩy bản đầu; Khánh Vân bổ sung thông tin đọc dữ liệu, tích hợp I/O, kiểm thử và phân tích lỗi CSV trên nhánh `docs/van-ai-usage`; Nghiêm Hạnh tạo nhánh mới từ `docs/van-ai-usage` để hoàn thiện các mục cá nhân.
- **Kiểm chứng:** Lịch sử Git xác nhận commit `ef8e6b3` (Nghiêm Hạnh) và `e46d083` (Khánh Vân, sửa 2 tệp, 48 dòng thêm, 4 dòng xóa). Các mục của Nghiêm Hạnh đã được đối chiếu với lịch sử trao đổi Gemini và commit trên repo. Chưa xác nhận việc kiểm chứng riêng của các thành viên khác.
- **Commit/issue liên quan:** [`ef8e6b3`](https://github.com/S0n1419/dot-product-parallelism/commit/ef8e6b3), [`e46d083`](https://github.com/S0n1419/dot-product-parallelism/commit/e46d083), [PR #11](https://github.com/S0n1419/dot-product-parallelism/pull/11), [PR #12](https://github.com/S0n1419/dot-product-parallelism/pull/12).
## Kế hoạch kiểm chứng chung

Những mục sau là **việc cần thực hiện hoặc bổ sung bằng chứng**, không khẳng định đã hoàn thành:

| Nội dung | Phương pháp | Kết quả / bằng chứng |
| --- | --- | --- |
| Build và test | Cấu hình Release, build và chạy CTest; lưu lệnh, compiler, hệ điều hành và output. | Đã có log lịch sử tại mục 9: build thành công, `dot` PASS, `io` FAIL do lặp header; chưa xác nhận chạy lại trên `main` sau sửa lỗi. |
| Race condition | Rà soát dữ liệu chia sẻ và OpenMP reduction; kiểm thử nhiều số luồng; cân nhắc công cụ phát hiện race tương thích với compiler/OpenMP. | Chưa xác nhận. |
| Deadlock | Rà soát đồng bộ và các vùng song song, ghi phạm vi kiểm tra và thử nghiệm. | Chưa xác nhận. |
| Sai số | So sánh với kết quả tham chiếu cho nhiều đầu vào và số luồng; kiểm tra hủy số, giá trị lớn/nhỏ và kết quả không hữu hạn. | Chưa xác nhận. |
| Rò rỉ tài nguyên | Rà soát vòng đời vectơ, stream, tệp tạm; chạy sanitizer/công cụ kiểm tra phù hợp nếu khả dụng. | Chưa xác nhận. |
| Hiệu năng | Ghi CPU, OS, compiler, build type, OpenMP, đầu vào, số luồng, warm-up, số lần lặp, trung vị và speedup. | Chưa có số liệu được xác nhận. |
| Nguồn và giấy phép | Ghi nguồn thuật toán/mã do AI dẫn, người kiểm tra, giấy phép và điều kiện sử dụng; nếu không có nguồn, ghi rõ. | Chưa xác nhận cho từng mục. |
| Thông tin được gửi cho AI | Thành viên xác nhận không gửi dữ liệu cá nhân, khóa, mã nguồn riêng tư hoặc đề chưa công bố. | Chưa xác nhận cho từng lượt sử dụng. |

## Mẫu bổ sung cho mỗi lần sử dụng AI

### [Số thứ tự]. [Tên công việc]

- **Thời gian:**
- **Người sử dụng:**
- **Công cụ/mô hình:**
- **Mục đích:**
- **Prompt hoặc tóm tắt prompt:**
- **Kết quả:**
- **Phần đã sử dụng:**
- **Chỉnh sửa của nhóm:**
- **Kiểm chứng:**
- **Nguồn và điều kiện sử dụng:**
- **Commit/issue liên quan:**

## Phụ lục: toàn bộ commit trong lịch sử `main` tại thời điểm tổng hợp

Bảng dưới đây bao gồm cả commit merge; không kết luận rằng AI được dùng cho từng commit. Ngày giờ là **thời gian tác giả Git (UTC)**, không phải ngày sử dụng AI. Nội dung commit là thông điệp Git, không phải mô tả chi tiết đã xác minh.

| Commit | Ngày giờ Git (UTC) | Tác giả Git | Thông điệp |
| --- | --- | --- | --- |
| [`c78af08`](https://github.com/S0n1419/dot-product-parallelism/commit/c78af086aa832db5804b375fec5f8ec340b84792) | 2026-12-07T15:35:29Z | S0n1419 | Hướng dẫn tái lập |
| [`1eb9d62`](https://github.com/S0n1419/dot-product-parallelism/commit/1eb9d6289ca24f3ad4f53929aabdce72a74a86c8) | 2026-12-07T15:16:09Z | Thái Sơn | Merge pull request #10 from S0n1419/main-test |
| [`fa25e66`](https://github.com/S0n1419/dot-product-parallelism/commit/fa25e664612f78ab99e8cae3082bcdda8cc31a5a) | 2026-12-07T15:20:55Z | S0n1419 | Update benchmark output and build configuration |
| [`401db07`](https://github.com/S0n1419/dot-product-parallelism/commit/401db0753bda52d5354eabecf78b9c0b561d2043) | 2026-12-07T12:26:55Z | Thái Sơn | Merge pull request #9 from S0n1419/feature/test_io |
| [`66394bc`](https://github.com/S0n1419/dot-product-parallelism/commit/66394bc00d2d914ada03ad702925a436f1313c5a) | 2026-12-07T12:13:46Z | S0n1419 | Refactor io.hpp sang lớp/namespace; sửa lỗi ghi header lặp trong write_result; viết lại test_io.cpp |
| [`87f7f9c`](https://github.com/S0n1419/dot-product-parallelism/commit/87f7f9cb0874bcd63623d922d62fb75ba18702ba) | 2026-12-07T11:04:31Z | Thái Sơn | Merge pull request #8 from S0n1419/feature/test-dot |
| [`e879c32`](https://github.com/S0n1419/dot-product-parallelism/commit/e879c32a8299133e80c68728df4bcf8efa0e3355) | 2026-12-01T16:48:30Z | vanartkh | Improve IO unit tests and integrate CTest |
| [`40983b2`](https://github.com/S0n1419/dot-product-parallelism/commit/40983b22050c5a8a3a621bd8de320e2f1d32af6d) | 2026-12-01T11:01:48Z | Nghiem Hanh | Bo sung cac unit test cho dot_serial, dot_parallel va check_same_size |
| [`104a7ab`](https://github.com/S0n1419/dot-product-parallelism/commit/104a7ab288f26da74c41ee51ce3290c5bbf4635f) | 2026-12-01T09:46:52Z | S0n1419 | Add check_same_size function to check exception |
| [`f5d5768`](https://github.com/S0n1419/dot-product-parallelism/commit/f5d57680e378695dabbefb2f6ee7df24540782b2) | 2026-12-01T09:19:08Z | S0n1419 | Move headers to include/dotprod/ |
| [`d954e4b`](https://github.com/S0n1419/dot-product-parallelism/commit/d954e4b4a301487f24be7faa3e095f47a19ccf44) | 2026-12-01T08:19:10Z | Thái Sơn | Merge pull request #7 from S0n1419/feature/io |
| [`8ebb371`](https://github.com/S0n1419/dot-product-parallelism/commit/8ebb3716b03cc1c432e07c6ba73768a6e09f7e87) | 2026-11-30T15:22:53Z | vanartkh | Them phan Vector, InputData va read_input trong io.hpp |
| [`f4f2b9e`](https://github.com/S0n1419/dot-product-parallelism/commit/f4f2b9e467935ed2c5aaf060ff1adcbc8543174e) | 2026-11-30T14:42:41Z | Nghiem Hanh | Them OutputData va write_result |
| [`6a4b99c`](https://github.com/S0n1419/dot-product-parallelism/commit/6a4b99c1f1c447ccc4e156c0553a140b6417e17a) | 2026-11-30T12:06:32Z | S0n1419 | Fix bug |
| [`17998bf`](https://github.com/S0n1419/dot-product-parallelism/commit/17998bfadf8efc787ce3a9b6348762775ed031a1) | 2026-11-30T12:02:39Z | Thái Sơn | Merge pull request #6 from S0n1419/feature/io |
| [`630d090`](https://github.com/S0n1419/dot-product-parallelism/commit/630d0908ac79fa423cb0ab25d30897d247ae3b91) | 2026-11-30T11:17:31Z | Thái Sơn | Merge pull request #5 from S0n1419/feature/van-read-input |
| [`b20ff41`](https://github.com/S0n1419/dot-product-parallelism/commit/b20ff41501ee2d0af0d03f5183a4faa30801f110) | 2026-11-30T11:14:59Z | Thái Sơn | Merge pull request #4 from S0n1419/feature/hanh-write-result |
| [`60b8395`](https://github.com/S0n1419/dot-product-parallelism/commit/60b8395c2bd51027f3c997c0f88e6d9722582fab) | 2026-11-30T11:14:23Z | Thái Sơn | Merge branch 'feature/van-read-input' into feature/hanh-write-result |
| [`63bde84`](https://github.com/S0n1419/dot-product-parallelism/commit/63bde84c319f891e8a258969f10bf2d5ba29f3e8) | 2026-11-30T11:13:55Z | S0n1419 | Merge branch 'main' of https://github.com/S0n1419/dot-product-parallelism |
| [`32e261f`](https://github.com/S0n1419/dot-product-parallelism/commit/32e261fda7d4a87c1574b73d9a8aea10c23affe9) | 2026-11-30T09:27:59Z | Thái Sơn | Merge pull request #3 from S0n1419/feature/timer |
| [`8e13391`](https://github.com/S0n1419/dot-product-parallelism/commit/8e133910e0fec88e4e971751036a1f93e2290b7f) | 2026-11-30T09:12:33Z | S0n1419 | Update README |
| [`76b70af`](https://github.com/S0n1419/dot-product-parallelism/commit/76b70af8d00ebbf57494073d56ea02e6398247ce) | 2026-11-30T08:32:02Z | S0n1419 | Add timer implementation |
| [`ed64e2e`](https://github.com/S0n1419/dot-product-parallelism/commit/ed64e2e8ad107d6192b2daa933190f8fbcbc2e71) | 2026-11-29T15:46:18Z | vanartkh | Update read_input and simplify input tests |
| [`23835a8`](https://github.com/S0n1419/dot-product-parallelism/commit/23835a891d62167e7e48e3f742685a7c6d195115) | 2026-11-29T15:11:02Z | Nghiem Hanh | Them ham write_result vao io.hpp |
| [`46fb395`](https://github.com/S0n1419/dot-product-parallelism/commit/46fb395027ba1c6b8a90fd55635855348d0f8f94) | 2026-11-29T15:02:32Z | vanartkh | Implement read_input and add input tests |
| [`20d5c64`](https://github.com/S0n1419/dot-product-parallelism/commit/20d5c643ec8b725b1d25dc432373c9e6e937d705) | 2026-11-29T14:50:39Z | S0n1419 | Add serial function to test |
| [`e674685`](https://github.com/S0n1419/dot-product-parallelism/commit/e674685eedc0c69b30c4dbc3ae5adce3c522ca68) | 2026-11-29T14:44:00Z | S0n1419 | Add serial dot product implementaion |
| [`73ba96d`](https://github.com/S0n1419/dot-product-parallelism/commit/73ba96d38c61f654c9b76386a58347b4ae5036df) | 2026-11-29T14:38:05Z | S0n1419 | Add module read, validataion, timer |
| [`dcc30b9`](https://github.com/S0n1419/dot-product-parallelism/commit/dcc30b917b7c693a861cc3f5ac75f8231c62fda1) | 2026-11-27T15:21:35Z | S0n1419 | Initial commit: parallel dot product with OpenMP |

### Commit bổ sung trên hai branch tài liệu

Hai commit này không thuộc lịch sử `main` tại `c78af08`; `docs/van-ai-usage` bao gồm cả hai, còn `docs/ai-usage-contributions` chỉ có commit đầu.

| Commit | Ngày giờ Git (UTC) | Tác giả Git | Thông điệp |
| --- | --- | --- | --- |
| [`ef8e6b3`](https://github.com/S0n1419/dot-product-parallelism/commit/ef8e6b396686aa53f122cfe7440916ef95856f28) | 2026-12-09T09:09:36Z | Nghiem Hanh | Them tep AI_USAGE.md va CONTRIBUTIONS.md |
| [`e46d083`](https://github.com/S0n1419/dot-product-parallelism/commit/e46d083ebb8898672c28d9d8c2f684a59f5c06de) | 2026-12-09T12:24:26Z | vanartkh | Update AI usage and contributions of Khanh Van |