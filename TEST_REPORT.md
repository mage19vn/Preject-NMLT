# Kết quả kiểm thử phương trình

Đã sửa các lỗi được phát hiện trong `TestCase_PhuongTrinh.xlsx` và chạy lại toàn bộ chương trình từ source hiện tại.

| Bộ kiểm thử | Kết quả |
|---|---:|
| Các ca trong Excel | 141/141 đạt |
| Các ca bổ sung | 37/37 đạt |
| Biên dịch với `-Wall -Wextra` | Không có cảnh báo |

Các ca bổ sung kiểm tra giới hạn `long long`, rút gọn chéo, nhập sai/thiếu dữ liệu, cấp ma trận không hợp lệ, phép chia số phức gần ngưỡng 0, luồng menu hỗn số/số phức và tiếp tục giải sau khi gặp lỗi tràn. Đã kiểm tra file lịch sử được ghi.

## Những lỗi đã sửa

| File | Thay đổi |
|---|---|
| `PhanSo.h`, `PhanSo.cpp` | Rút gọn và chuẩn hóa dấu; từ chối mẫu 0; không treo khi nhập lỗi/EOF; kiểm tra tràn trước khi tính; rút gọn chéo; tránh tràn khi so sánh; thêm phép đổi dấu cho hỗn số |
| `Solver.h` | Bỏ nghiệm `-0`; đặt lại kết quả mỗi lần giải; kiểm tra số 0 đúng cho hỗn số/số phức; báo hệ số hoặc nghiệm số thực không hữu hạn; báo ma trận suy biến theo đề |
| `MaTran.cpp` | Thoát khi nhập lỗi/EOF; kiểm tra cấp 1–4 và phần tử hữu hạn; không trả ma trận giả khi khác cấp hoặc không có nghịch đảo; bỏ `-0` trong kết quả nghịch đảo |
| `HonSo.cpp` | Chuyển sang phân số bằng các toán tử có kiểm tra tràn, tránh `llabs(LLONG_MIN)` và phép nhân tràn; rút gọn khi gán; không tạo đối tượng từ dữ liệu nhập thất bại |
| `SoPhuc.h` | Thêm `std::` cho tham số luồng nhập/xuất để header biên dịch độc lập |
| `TienIchSoThuc.h` | Sửa dấu `;`, `std::ostringstream`, `std::string` và thống nhất tên `soThucToString` |
| `SoPhuc.cpp` | Sửa ngoặc trong phép chia; kiểm tra số chia 0 theo từng thành phần; từ chối đầu vào không hữu hạn; in dấu cách thay cho TAB |
| `main.cpp` | Bật đủ các lựa chọn số nguyên, số thực, phân số, ma trận, hỗn số, số phức; kiểm tra token số nguyên/số thực đầy đủ; bắt lỗi và tiếp tục menu; ghi lịch sử giải |
| `.gitignore` | Bỏ qua executable, file build, cache, log, lịch sử chạy, file tạm và file sinh bởi IDE; giữ source, Excel đầu vào, script và báo cáo |

Giữ tên và cách viết có sẵn ở những phần không cần sửa lỗi. Các operator phân số vẫn dùng `kq`, `temp` và gọi lại toán tử như ban đầu; bổ sung kiểm tra tràn và xử lý giá trị biên ở chỗ cần thiết. Phần code mới dùng tên tiếng Anh và không thêm comment. Comment cũ của bạn được giữ.

Các phép tính phân số dùng `long long`, không dùng kiểu 128 bit. Có dùng `unsigned long long` để lấy độ lớn của `LLONG_MIN` an toàn. Nếu bước trung gian vẫn vượt giới hạn sau rút gọn, chương trình báo tràn thay vì trả kết quả sai; một số biểu thức có kết quả cuối nhỏ vẫn có thể bị từ chối khi bước trung gian quá lớn.

## Đọc kết quả

- [Excel kết quả từng ca](build/equation-tests/Equation_Test_Results.xlsx), sheet `Latest Results`.
- [Đầu ra thực tế của 141 ca](build/equation-tests/results.json).
- [Kết quả 37 ca bổ sung](build/equation-tests/additional.json).
- [Log biên dịch chương trình](build/equation-tests/build-main.log).
- [Log biên dịch độc lập số phức](build/equation-tests/build-complex.log).

Excel đầu vào được giữ nguyên, gồm cả những ghi chú lỗi cũ. Sheet `Latest Results` chứa kết quả chạy hiện tại. Các ca không hợp lệ của hàm ma trận được tính đạt khi ném ngoại lệ có đúng thông báo lỗi và không trả ma trận giả; chương trình kiểm thử ghi ngoại lệ với tiền tố `EXC:`.

File kết quả nằm trong `build/`, được Git bỏ qua. Sau khi clone, chạy script để tạo lại. Bộ kiểm thử cần Python có `openpyxl` và g++ hỗ trợ C++17.

```powershell
python scripts/test_equations.py
g++ -std=c++17 -Wall -Wextra main.cpp PhanSo.cpp MaTran.cpp HonSo.cpp SoPhuc.cpp -o main.exe
.\main.exe
```

Lịch sử giải nằm trong `equation_history.txt`. `main.exe` tại thư mục gốc được cập nhật bằng bản build đã kiểm thử.
