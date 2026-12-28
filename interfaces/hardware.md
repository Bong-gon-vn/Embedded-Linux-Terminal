# Phần cứng, Device Tree và driver

Ví dụ, dây **UP** đi từ **J1-4** đến **J8-11 (BCM17)**. Nhấn UP kéo GPIO xuống thấp, còn app đọc **bit 0 = 1**. Bảng dưới theo [PDF M1 AS-WIRED ngày 28/12/2026](../hardware/schematic/ST7789_Pi4B_Ban_giao_M1.pdf). **J8** là header 40 chân trên Pi 4B, **J1/J2** là hai hàng dây trên perfboard.

## Sáu nút — J1

| J1 | Nút | J8 | BCM | Bit UAPI | DT property |
|---:|---|---:|---:|---:|---|
| 1 | DOWN | 13 | 27 | 1 | `down-gpios` |
| 2 | LEFT | 15 | 22 | 2 | `left-gpios` |
| 3 | RIGHT | 16 | 23 | 3 | `right-gpios` |
| 4 | UP | 11 | 17 | 0 | `up-gpios` |
| 5 | SELECT | 18 | 24 | 4 | `select-gpios` |
| 6 | RETURN | 22 | 25 | 5 | `return-gpios` |

Sáu nút thường hở dùng pull-up nội Pi, không có điện trở kéo lên ngoài. GND chung với LCD qua **J2-2 → J8-39**. Các property active-low trong overlay khớp bảng BCM. [Overlay nút](../kernel/overlays/project-buttons-overlay.dts) · [UAPI nút](buttons.md)

## LCD ST7789 — J2

| J2 | Chân socket LCD | Tín hiệu | J8 | BCM / chức năng |
|---:|---:|---|---:|---|
| 1 | 1 | VCC | 1 | 3,3 V |
| 2 | 2 | GND | 39 | GND chung |
| 3 | 3 | CS | 24 | BCM8 / SPI0 CE0 |
| 4 | 4 | RESET | 31 | BCM6 / active-low trong DTS |
| 5 | 5 | DC | 29 | BCM5 / active-high trong DTS |
| 6 | 6 | SDI | 19 | BCM10 / SPI0 MOSI |
| 7 | 7 | SCK | 23 | BCM11 / SPI0 SCLK |
| 8 | 8 | LED / BL | 32 | BCM12 / active-high trong DTS |
| 9 | 9 | SDO | 21 | BCM9 / SPI0 MISO |

Socket LCD 10–14 là các chân touch, để hở. J8-4 và J8-6 dành cho quạt. PDF xác nhận SDO có dây đến MISO. Driver LCD 1.1 hiện chỉ ghi SPI. [Overlay LCD](../kernel/overlays/project-lcd-overlay.dts) · [UAPI LCD và cấu hình chạy](display.md)

## Giao tiếp với driver

- Nút dùng `project-buttons-overlay.dts` với `compatible = "elt,buttons"`. Linux GPIO cung cấp descriptor và IRQ cho cả hai cạnh.
- LCD dùng `project-lcd-overlay.dts` với `compatible = "elt,st7789"`, `reg = <0>` cho CE0 và SPI mode 3. Overlay bật SPI0 và tắt `spidev0` để tránh trùng CE0. Driver đăng ký device node sau khi probe và khởi tạo panel thành công.

**Cần xác minh tại G2.** M1 xác nhận dòng và mạch cấp tải backlight. PDF ghi dây BL vào GPIO12 và chưa có số đo dòng. M3 kiểm resolved Device Tree, pinmux, GPIO/CS ownership và xung đột trên Pi. M4 kiểm clock ổn định, geometry, offset, màu và init sequence trên panel. Khả năng đọc từ panel qua SDO chưa được xác minh. [Hướng dẫn overlay](../kernel/overlays/README.md) · [Giao ước](../docs/phase0/08_INTERFACE_CONTRACTS.md) · [Hạng mục còn mở](../docs/phase0/00_BASELINE.md#hạng-mục-còn-mở)
