# LCD Driver — UAPI v1 LOCKED, geometry TBD

**LOCKED** ST7789 qua hardware SPI và Linux SPI framework, custom character device, Full Frame trước. Landscape là hướng thiết kế. Geometry 320×240 phụ thuộc panel thật và chưa freeze ABI. M4/M5 xác minh geometry và review lifecycle/concurrency còn TBD ở G2. [LCD Driver](../docs/phase0/06_LCD_DRIVER.md) · [Contract gốc](../docs/phase0/08_INTERFACE_CONTRACTS.md)

- `/dev/project_lcd` mở write-only, Single Writer. Open cạnh tranh trả `EBUSY`.
- Frame RGB565, 2 byte/pixel, row-major. Tọa độ (0,0) trên trái, x sang phải, y xuống dưới. Offset byte `(y * width + x) * 2`. Geometry dự kiến cho 153 600 byte mỗi frame.
- Wire format high byte trước, low byte sau, độc lập endian của CPU. Đỏ `F800 → F8 00`, xanh lá `07E0 → 07 E0`, xanh dương `001F → 00 1F`. App giữ giá trị số RGB565, backend Pi serialize. Driver xử lý RGB/BGR và mapping panel.
- Một `write()` gửi trọn một frame, không header, padding hay tích lũy frame thiếu. **Đã chốt** `count = 0` trả 0, không gửi command hoặc pixel data qua SPI. Kích thước dương sai trả `EINVAL`. Driver xác thực và copy đầy đủ trước khi chia transfer theo giới hạn SPI/panel.
- Giao dịch đồng bộ trả đủ count khi thành công hoặc lỗi khi thất bại. Không trả thành công một phần frame. Lỗi SPI có thể để lại màn hình cập nhật dở và không bảo đảm cập nhật nguyên tử. Phục hồi bằng gửi lại trọn frame khi an toàn. Kiểm chứng màu, orientation và offset bằng quan sát thực tế. [L01–L07](../docs/phase0/11_TEST_PLAN.md)

Thông số SPI, init sequence, geometry, BL và RGB/BGR của panel còn TBD. P0 giữ BL luôn bật nếu mạch/module cho phép, PWM ngoài phạm vi bắt buộc. Dùng mạch cấp tải phù hợp. [Hardware/DT](hardware.md)
