# LCD Driver — UAPI v1 LOCKED, geometry TBD

Sau khi app đổi lựa chọn trong menu, backend Pi gửi **một khung hình RGB565** vào `/dev/project_lcd` bằng một lần gọi `write()`. Nếu panel đúng khổ dự kiến 320×240, mỗi khung có 153.600 byte (320 × 240 × 2).

## Dữ liệu của một khung hình

- Full Frame là cách truyền của bản đầu. Mỗi pixel RGB565 chiếm 2 byte. Các pixel đi theo từng hàng (row-major), từ góc trên trái `(0, 0)`. Trục x sang phải, trục y xuống dưới. Offset byte là `(y * width + x) * 2`. Khung chỉ chứa pixel, không kèm header hay padding.
- App giữ giá trị số RGB565. Backend Pi serialize byte cao trước, byte thấp sau, độc lập với endian của CPU. Ví dụ, đỏ `0xF800` gửi `F8 00`, xanh lá `0x07E0` gửi `07 E0`, xanh dương `0x001F` gửi `00 1F`.
- Driver xử lý thứ tự màu RGB/BGR và mapping của panel ST7789 rồi truyền qua hardware SPI bằng Linux SPI framework.

## App ghi vào LCD

Character device `/dev/project_lcd` mở ở chế độ write-only. Chỉ một writer được mở thiết bị. Lần mở cạnh tranh trả `EBUSY`.

| Trường hợp | Hành vi LOCKED |
|---|---|
| `count = 0` | Trả 0, không gửi command hay pixel qua SPI. |
| Kích thước dương sai | Trả `EINVAL`. Driver không tích lũy dữ liệu để ghép khung thiếu. |
| Đúng kích thước | Driver kiểm tra và copy đủ khung trước khi chia transfer theo giới hạn SPI và panel. `write()` chờ truyền xong và trả đủ `count` nếu thành công. |
| Truyền SPI thất bại | Trả lỗi, không trả thành công một phần. Màn hình có thể đã đổi một phần. Khi an toàn, app phục hồi bằng cách gửi lại cả khung. |

## Xác minh trên panel

Hướng hiển thị là landscape. Geometry 320×240 vẫn dự kiến và chưa được khóa vào ABI. M4 và M5 xác minh geometry và review lifecycle, concurrency tại G2. SPI, init sequence, backlight (BL) và RGB/BGR của panel còn TBD. Dùng hình mẫu trên panel thật để kiểm màu, orientation và offset.

Ở P0, giữ BL luôn bật nếu mạch hoặc module cho phép. Dùng mạch cấp tải phù hợp. PWM nằm ngoài phạm vi bắt buộc. [Hardware/DT](hardware.md) · [Kiến trúc](../docs/architecture.md#nguyên-tắc-triển-khai) · [Giao ước](../docs/phase0/08_INTERFACE_CONTRACTS.md) · [L01–L07](../docs/phase0/11_TEST_PLAN.md)
