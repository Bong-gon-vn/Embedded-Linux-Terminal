# 00 — Baseline, phạm vi, ADR

## Yêu cầu môn học

Nguồn chính thức: [Final Project Description HK1-26-27.pdf](../references/Final%20Project%20Description%20HK1-26-27.pdf), mục Đánh giá cuối kỳ, lựa chọn 2 (phát triển hệ thống nhúng Linux). Nhóm tối đa 5 SV. Viết driver LCD hoặc LED 7 đoạn, kết hợp button. Driver dạng module và cài đặt là mức độ đáp ứng; biên dịch chung với kernel là mức độ tốt. Viết chương trình test và ứng dụng driver để giao tiếp input/output; tự chọn nội dung demo. Raspberry Pi hoặc kit tương tự. Demo phần cứng, trình bày và vấn đáp, báo cáo 25–30 trang; tiếng Anh với lớp tiếng Anh; trang ngay sau bìa phải ghi rõ đóng góp từng thành viên. Lab C404B tuần 8 và 9 (Thứ 3 cả ngày) cho nhóm mượn kit, tự trang bị lưu trữ và ngoại vi; đối chiếu lịch thật với giảng viên. Không nhầm yêu cầu PCB bắt buộc của lựa chọn AVR với lựa chọn Linux. **Hai tuần là thời hạn kế hoạch đã được xác nhận bởi giảng viên**
## Những gì nhóm đã chốt

- **Thiết bị và khởi động.** Dùng Raspberry Pi 4 Model B chạy Raspberry Pi OS Lite Stable 64-bit. Khởi động trực tiếp từ USB bằng firmware của Pi và giữ cơ chế initramfs mặc định. U-Boot nằm ngoài phạm vi hiện tại. [Phần mềm](../software_n_tools.md#thành-phần-dự-án)
- **Nút và LCD.** Sáu nút nối GND, dùng điện trở kéo lên, nhấn tương ứng mức thấp. Driver dùng API GPIO của Linux và nhận ngắt khi nhấn lẫn khi thả. Lọc rung tiếp điểm mặc định 20 ms. LCD ST7789 2,8 inch dùng SPI phần cứng và nhận cả khung hình. Hướng hiển thị ngang đã chốt, còn 320×240 là dự kiến cần kiểm tra trên panel thật. [Phần cứng](../hardware_info.md)
- **Hai driver và cách app giao tiếp.** Mỗi driver có một tệp thiết bị và một Device Tree Overlay riêng. App đọc trạng thái ổn định hiện tại của nút, driver báo khi có thay đổi. Mỗi thiết bị chỉ cho một phiên đọc nút hoặc ghi LCD độc lập. [Giao ước](08_INTERFACE_CONTRACTS.md)
- **Ứng dụng và build.** Dùng C17 và đồ họa tự viết. Bản trên Pi gọi driver thật, bản desktop dùng SDL2 để phát triển và kiểm thử trên máy tính. Dùng CMake và Ninja cho app. Build cho Pi từ máy phát triển là luồng chính, có thể build ngay trên Pi khi cần. Giữ script build và phiên bản đã chốt. [Công cụ](../software_n_tools.md)
- **Bắt buộc cho demo.** Boot kernel ARM64 tự build từ USB. Kiểm thử độc lập hai driver dạng module (`.ko`), rồi chạy app trên Pi và thử bản desktop. App có menu, theo dõi hệ thống, đồng hồ, bấm giờ, đếm ngược và kiểm tra phần cứng. Nộp báo cáo.
- **Sau khi bản chính chạy ổn.** Tích hợp hai driver vào kernel, bật tự khởi động bằng systemd sau khi đã kiểm tra chế độ chạy thủ công, rồi hoàn thiện quy trình phục hồi.
- **Chỉ khi còn thời gian.** Cập nhật một phần màn hình, Pomodoro hoặc game. Network Boot/NFS/TFTP được hoãn. Cảm biến, âm thanh, motor và AI nằm ngoài bản demo.
- **Chia việc.** Năm thành viên phụ trách theo [README](../../README.md#phân-công) và dùng [quy trình Git của nhóm](../../AGENTS.md#làm-việc-theo-gate).

## Lịch sử Q01

Ngày 20/12/2026, nhóm ghi nhận phản hồi giảng viên cho phép dùng API subsystem Linux khi nhóm tự viết driver. Mức đáp ứng là driver dạng module được cài và thử với app. Mức nâng cao là driver built-in và kernel boot cùng chức năng. Báo cáo cần truy vết từ syscall qua callback nhóm viết đến API kernel và controller.

## Hạng mục còn mở

| Mốc | Cần khóa | Phụ trách |
|---|---|---|
| G1 | Image/hash, Linux commit, config/toolchain và sysroot | M2/M3, M5 phối hợp về app. [Hồ sơ G1](../software_n_tools.md#hồ-sơ-cần-chốt-tại-g1) |
| G2 phần cứng | Nguồn, pinout, geometry, SPI/CS/polarity và binding thật | M1/M3/M4. [Khảo sát](../hardware_info.md) |
| G2 giao tiếp | Lifecycle, đồng thời, unbind và quyền chạy | Owner liên quan. [Giao ước](08_INTERFACE_CONTRACTS.md) |
| Dùng Pi chung | Lịch, quyền Pi/USB/SSH/EEPROM, nguồn và bộ rollback | Q14 là đề xuất M2 điều phối. Xác nhận quyền trước từng lượt. [Boot guide](../../boot/boot-guide.md) |

Q15 Network Boot/NFS/TFTP hoãn. Trạng thái các mốc theo [tiến độ](../progress.md).
