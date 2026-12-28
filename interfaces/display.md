# LCD Driver — UAPI v1 LOCKED

Khi menu đổi ô, app Pi gửi **một khung RGB565 đầy đủ** vào `/dev/project_lcd`. Cấu hình hiện tại dùng **320×240 ngang**, tức **153.600 byte**. Ví dụ pixel đỏ `0xF800` được gửi thành `F8 00`.

## Khung hình và SPI

- Khung đi theo từng hàng từ góc trên trái `(0, 0)`. Trục x sang phải, trục y xuống dưới. Offset byte của pixel là `(y * width + x) * 2`. Khung chỉ chứa pixel, không có header hay padding.
- Backend Pi gửi byte cao trước. Xanh lá `0x07E0` thành `07 E0`, xanh dương `0x001F` thành `00 1F`.
- Driver ST7789 **1.1** giữ bản sao khung trước và chỉ gửi vùng pixel đổi qua SPI khi có thể. Khung giống hệt trả đủ `count` và bỏ qua SPI. Lần ghi đầu sau `open()`, lần ghi tiếp theo sau lỗi SPI, hoặc khi bật `full_frame` sẽ gửi cả khung. Backend Pi cũng bỏ qua khung trùng với lần ghi thành công trước đó. [Mã driver](../drivers/st7789/project_lcd.c) · [Backend Pi](../application/platform/pi/pi_display.c)

## App ghi vào LCD

Mở `/dev/project_lcd` ở chế độ write-only. Chỉ một writer được mở thiết bị. Lần mở cạnh tranh trả `EBUSY`.

| Trường hợp | Hành vi |
|---|---|
| `count = 0` | Trả 0, không gửi command hay pixel qua SPI. |
| Kích thước dương sai | Trả `EINVAL`, không tích lũy các đoạn ghi để ghép khung. |
| Đúng kích thước | Copy đủ khung trước khi phát SPI. Copy lỗi trả `EFAULT` và không phát SPI. Nếu thành công, trả đủ `count` sau khi truyền xong. |
| Lỗi SPI | Trả lỗi. Panel có thể đã đổi một phần. Lượt ghi hợp lệ tiếp theo sẽ gửi cả khung. App Pi hiện dừng vòng lặp khi backend trả lỗi ghi. |

## Cấu hình panel hiện tại

| Mục | Giá trị |
|---|---|
| Đấu dây | SPI0/CE0, SDO đã nối MISO. Driver 1.1 chỉ gửi command và pixel, mọi lời gọi SPI ở đường truyền này đều có độ dài nhận bằng 0. |
| Overlay nguồn | SPI mode 3, `spi-max-frequency = 10000000`. |
| Gói tích hợp M2 | Script nạp `project-lcd-8mhz.dtbo`, đặt giới hạn **8 MHz**. |
| Geometry | `width = 320`, `height = 240`, offset X/Y bằng 0, `madctl = 0x60`, `invert-colors` chưa bật trong DTS. |

**Cần xác minh.** Geometry trên là giá trị app và overlay đang dùng, chưa khóa vào ABI. Dùng `test_lcd colors pattern` để kiểm màu, chiều và góc trên panel thật. Dùng `test_lcd partial` và `last_bytes` để kiểm lượng dữ liệu gửi của driver 1.1. Clock tối đa ổn định và kết quả chạy driver 1.1 trên panel còn cần ghi nhận. [Pinout và backlight](hardware.md) · [DTS của LCD](../kernel/overlays/project-lcd-overlay.dts) · [Hướng dẫn kiểm thử M4](../drivers/st7789/README.md) · [Giao ước](../docs/phase0/08_INTERFACE_CONTRACTS.md)
