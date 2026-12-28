# T11 · Device Tree cho Raspberry Pi 4B

Đầu vào M3 ngày 23/12/2026 theo `M1_submission.zip`, `project-lcd-overlay.dts` của M4 và xác nhận của người phụ trách M3. Tài liệu cũ ghi RST24 và DC25 trùng nút, bỏ cách đấu đó. Số BCM và số chân J8 khác nhau.

| Tín hiệu | BCM | J8 | Thuộc tính và cách dùng |
|---|---:|---:|---|
| UP | 17 | 11 | `up-gpios`, bit 0 |
| DOWN | 27 | 13 | `down-gpios`, bit 1 |
| LEFT | 22 | 15 | `left-gpios`, bit 2 |
| RIGHT | 23 | 16 | `right-gpios`, bit 3 |
| SELECT | 24 | 18 | `select-gpios`, bit 4 |
| RETURN | 25 | 22 | `return-gpios`, bit 5 |
| SPI0 CS0 | 8 | 24 | CE0, `reg=<0>`, tắt `spidev0` |
| SPI0 MOSI | 10 | 19 | SDI |
| SPI0 MISO | 9 | 21 | SDO theo M1, chiều ghi LCD không cần đọc |
| SPI0 SCLK | 11 | 23 | 10 MHz tối đa, CPOL=1, CPHA=1 |
| DC | 5 | 29 | `dc-gpios` active-high |
| RESET | 6 | 31 | `reset-gpios` active-low |
| BL | 12 | 32 | `backlight-gpios` active-high, tín hiệu điều khiển mạch cấp tải |

M1 ghi VCC J8-1 và GND J8-39, dành J8-4/6 cho quạt. Chân touch NC. M1 ghi chú chưa xác nhận điện ở LED. Giữ LED rời GPIO cho đến khi M1/M4 xác minh mạch điều khiển trên phần cứng. Sơ đồ logic trong DT không xác nhận dòng tải.

Thử trên Pi với kernel stock cho thấy LCD trắng ở 10 MHz và lên hình ở 1 MHz. Overlay T11 trong gói M3 dùng 10 MHz. Chọn tốc độ đã thử ổn định trên panel khi chuẩn bị overlay để chạy Pi.

- [Nút](project-buttons-overlay.dts) dùng `elt,buttons`, input pull-up và active-low. Nút nhấn nối GND. M1 dùng IRQ cả hai cạnh và delayed work 20 ms. `/dev/project_buttons` trả snapshot một byte. Ký hiệu của nhóm pin là `elt_keys`, tên thuộc tính giống driver M1.
- [LCD](project-lcd-overlay.dts) dùng `elt,st7789`. Cổng `/dev/project_lcd` nhận 320×240 RGB565, byte cao trước, 153600 byte/lần ghi, offset 0/0 và MADCTL 0x60. M4/M5 kiểm thực tế bốn góc, chiều xoay và màu. Không bật thêm overlay LCD hoặc thiết bị khác trên CE0.

## Kiểm từ thư mục gốc repo

~~~bash
bash kernel/tests/overlay.sh "$HOME/ELT/evidence/stock-pi4.dtb" "$(mktemp -d)"
~~~

Lệnh biên dịch hai DTBO bằng dtc, kiểm fixup, ghép riêng từng file và cả hai thứ tự bằng fdtoverlay. Một bản lỗi cố ý gán RESET=24 phải bị từ chối. Lặp lại trên DTB của bản custom. M2 đặt hai tệp `project-buttons.dtbo` và `project-lcd.dtbo` trong thư mục overlays trên USB thử tương ứng. Hai dòng chỉ áp dụng sau khi boot baseline ổn và đã kiểm mạch.

~~~ini
dtoverlay=project-buttons
dtoverlay=project-lcd
~~~

M2 tránh khai báo trùng hoặc cấu hình SPI ghi đè. Kiểm trạng thái thực tế bằng `meta/check-pi.sh` và kiểm tra pinmux. Gỡ hai dòng đã thêm để quay về cấu hình baseline nếu cần.
