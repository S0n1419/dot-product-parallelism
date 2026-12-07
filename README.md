# Tích vô hướng song song

Dự án so sánh phép tính tích vô hướng tuần tự với phiên bản song song dùng
OpenMP. Chương trình đo thời gian với nhiều số luồng, đối chiếu kết quả song
song với kết quả tuần tự và ghi báo cáo dạng văn bản.

## Yêu cầu

- CMake 3.16 trở lên
- Trình biên dịch hỗ trợ C++17
- OpenMP
- Trên Windows, các lệnh bên dưới giả định MSYS2 UCRT64 MinGW được cài tại
  `C:\msys64\ucrt64`

Nếu MinGW được cài ở vị trí khác, hãy thay đường dẫn trình biên dịch và
`mingw32-make.exe` trong lệnh cấu hình.

## Cấu hình, build và kiểm thử

Chạy các lệnh sau trong PowerShell tại thư mục gốc của repository. Thư mục
`build` mới giúp tránh xung đột với thư mục đã được cấu hình bằng CMake
generator khác.

```powershell
cmake -S . -B build -G "MinGW Makefiles" `
  -DCMAKE_CXX_COMPILER="C:\msys64\ucrt64\bin\g++.exe" `
  -DCMAKE_MAKE_PROGRAM="C:\msys64\ucrt64\bin\mingw32-make.exe"
cmake --build build --clean-first
ctest --test-dir build --output-on-failure
```

### Dùng thư mục `build-mingw`

Để cấu hình và build trong thư mục `build-mingw`, dùng các lệnh sau:

```powershell
cmake -S . -B build-mingw -G "MinGW Makefiles" `
  -DCMAKE_CXX_COMPILER="C:\msys64\ucrt64\bin\g++.exe" `
  -DCMAKE_MAKE_PROGRAM="C:\msys64\ucrt64\bin\mingw32-make.exe"
cmake --build build-mingw --clean-first
ctest --test-dir build-mingw --output-on-failure
.\build-mingw\main.exe
```

Nếu `build-mingw` đã được cấu hình bằng generator khác, chẳng hạn
`NMake Makefiles`, CMake sẽ không cho đổi generator trong cùng thư mục. Hãy
dùng một thư mục build mới hoặc làm mới cache CMake trước khi chạy lệnh cấu hình.

## Định dạng tệp đầu vào

Tệp đầu vào gồm đúng ba dòng:

1. Số nguyên dương `n`
2. Đúng `n` giá trị hữu hạn của vector A
3. Đúng `n` giá trị hữu hạn của vector B

Tệp đầu vào mặc định là `examples/input.txt`. Dự án có các bài kiểm thử tự động
cho thao tác với vector và các trường hợp tệp đầu vào không hợp lệ.

## Chạy benchmark

Chạy lệnh từ thư mục gốc repository để chương trình tìm thấy đường dẫn đầu vào
mặc định:

```powershell
.\build\main.exe
```

Nếu đã build bằng `build-mingw`, chạy executable tương ứng:

```powershell
.\build-mingw\main.exe
```

Chương trình cũng nhận đường dẫn tệp đầu vào và đường dẫn báo cáo tùy chọn:

```powershell
.\build\main.exe examples\input.txt result.txt
```

Báo cáo được in ra terminal và mặc định lưu vào `result.txt`. Tệp báo cáo sẽ
bị ghi đè mỗi lần chạy. Nếu chỉ định đường dẫn báo cáo riêng, chương trình vẫn
ghi báo cáo văn bản theo cùng định dạng.

## Quy trình benchmark và kết quả

- Phép tính tuần tự được đo làm mốc so sánh.
- Mỗi cấu hình có một lượt khởi động (warm-up). Sau đó, chương trình đo 50 lượt
  nếu `n < 10,000`, hoặc 5 lượt trong các trường hợp còn lại.
- Các cấu hình song song dùng số luồng `1, 2, 4, 8, ...` đến số luồng tối đa
  OpenMP hỗ trợ; chương trình bổ sung giá trị tối đa nếu đó không phải lũy thừa
  của 2.
- Báo cáo gồm thời gian trung vị, speedup, tỉ lệ hiệu quả và kết quả tích vô
  hướng. Speedup = `trung vị tuần tự / trung vị song song`; tỉ lệ hiệu quả =
  `speedup / số luồng`.
- Mỗi kết quả song song được đối chiếu với kết quả tuần tự trước khi ghi báo
  cáo.

Với tệp đầu vào đi kèm, tích vô hướng là `5217.567264`. Thời gian, speedup và tỉ
lệ hiệu quả phụ thuộc vào máy, trình biên dịch và tải hệ thống nên có thể thay
đổi giữa các lần chạy. Để so sánh, hãy dùng cùng tệp đầu vào và cấu hình build.
