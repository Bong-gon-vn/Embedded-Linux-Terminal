# LCD Driver ST7789 (M4)

Driver kernel cho LCD ST7789 2,8 inch qua SPI phần cứng của Raspberry Pi 4. Build ra `project_lcd.ko`, tạo `/dev/project_lcd` theo [UAPI-LCD v1](../../interfaces/display.md).

## Các file

| File | Nội dung |
|---|---|
| `project_lcd.c` | Code driver |
| `Makefile` | Kbuild: build module ngoài cây, hoặc dùng trong kernel tree khi tích hợp built-in |
| `Kconfig` | `CONFIG_ELT_ST7789` (tristate) cho bước built-in của M3 |
| `../../tests/drivers/test_lcd.c` | Chương trình thử độc lập L02–L06 |

## Driver thực hiện UAPI-LCD v1 thế nào

| Giao ước | Trong driver |
|---|---|
| `/dev/project_lcd`, chỉ tạo sau khi probe và init panel thành công | `misc_register()` là bước cuối của `lcd_probe()` |
| Mở `O_WRONLY`, một writer, lần mở cạnh tranh trả `EBUSY` | `lcd_open()` từ chối mode khác `O_WRONLY`, dùng `test_and_set_bit` cho cờ writer |
| `write(count = 0)` trả 0, không phát SPI | Trả 0 trước mọi lệnh khóa và SPI |
| Kích thước dương sai trả `EINVAL`, không ghép khung thiếu | So `count` với `width * height * 2` trước khi copy |
| Copy lỗi trả `EFAULT`, không phát SPI | `copy_from_user` cả khung trước khi gửi command nào |
| Khung hợp lệ: chờ truyền xong, trả đủ `count` hoặc trả lỗi | `CASET/RASET/RAMWR` rồi `spi_sync`, không trả thành công một phần |
| RGB565 byte cao trước do app xếp | Driver gửi nguyên byte, không đổi thứ tự |
| Driver tự chia transfer theo giới hạn controller | Chia theo `spi_max_transfer_size`/`spi_max_message_size`, tối đa 32 KiB mỗi transfer, gom vào một `spi_message` để CS giữ tích cực |
| RGB/BGR và hướng panel do driver xử lý | Thanh ghi `MADCTL` lấy từ Device Tree |
| Gỡ thiết bị: không leak/UAF, màn hình và BL về trạng thái an toàn (L07) | `remove()` chặn mở mới, chờ khung đang gửi, tắt BL, `DISPOFF` + `SLPIN`. fd còn mở nhận `ENODEV`. Bộ nhớ giữ bằng `kref` tới khi fd cuối đóng |
| P0 giữ BL luôn bật | Bật BL sau khi xóa màn hình về đen |

Luồng gọi để truy vết khi vấn đáp: `write()` → VFS → `lcd_write()` → `copy_from_user()` → `lcd_cmd()`/`spi_write_then_read()` cho command, `gpiod_set_value_cansleep()` cho DC → `spi_sync()` → driver controller `spi-bcm2835` → thanh ghi SPI của BCM2711.

## Partial update (bản 1.1): driver tự so sánh

App vẫn gửi cả khung bằng một lần `write()`, UAPI-LCD v1 giữ nguyên. Driver giữ `shadow`, bản sao khung đang hiển thị (thêm 153.600 byte RAM với khung 320×240), và chỉ gửi phần khác:

1. So từng hàng của khung mới với `shadow`, tìm cột đầu và cột cuối khác nhau.
2. Gộp các hàng thành vùng chữ nhật nếu phần pixel gửi thừa không quá 256 byte (`LCD_WINDOW_COST`, giá trị ước lượng).
3. Đặt `CASET/RASET` theo từng vùng rồi gửi pixel. Khung giống hệt thì không phát SPI và vẫn trả đủ `count`.

Driver gửi lại cả khung ở khung đầu tiên sau mỗi lần `open()`, sau lỗi SPI, hoặc khi `full_frame=1`.

| Tham số trong `/sys/module/project_lcd/parameters/` | Ý nghĩa |
|---|---|
| `full_frame` | `1`: luôn gửi cả khung như bản cũ, dùng để so sánh hiệu năng |
| `last_bytes` | Số byte pixel đã gửi ở lần `write()` gần nhất |

Giới hạn: pixel hỏng do nhiễu SPI ở vùng không đổi sẽ còn trên màn hình tới lần gửi cả khung kế tiếp.

## Build

**Module (mức đáp ứng).** Dùng build context của M3: cùng release, config, generated headers và `Module.symvers`.

```sh
cd repo/drivers/st7789
make KDIR=/duong/dan/kernel-build      # ra project_lcd.ko
```

**Built-in (mức tốt).** M3 chép thư mục này vào kernel tree, ví dụ `drivers/misc/elt_st7789/`, rồi thêm hai dòng:

```make
# drivers/misc/Makefile
obj-y += elt_st7789/
```

```kconfig
# drivers/misc/Kconfig, trước endmenu
source "drivers/misc/elt_st7789/Kconfig"
```

Sau đó bật `CONFIG_ELT_ST7789=y`. Vị trí trong cây và cách gộp với Button Driver do M3 quyết định.

**Chương trình thử:**

```sh
cd repo/tests/drivers
aarch64-linux-gnu-gcc -std=c17 -O2 -Wall -Wextra -o test_lcd test_lcd.c
```

## Device Tree (PROPOSED, chờ duyệt G2)

`compatible = "elt,st7789"` là LOCKED. Tên property dưới đây là đề xuất của M4, cần M1/M3/M4 duyệt.

| Property | Bắt buộc | Mặc định | Ý nghĩa |
|---|---|---|---|
| `reg` | Có | | Chip select, dự kiến CE0 = 0 |
| `spi-max-frequency` | Có | | Khởi đầu 10 MHz |
| `spi-cpol`, `spi-cpha` | Không | mode 0 | Có cả hai = mode 3 (PDF bàn giao đề xuất mode 3) |
| `dc-gpios` | Có | | Chân DC, active high |
| `reset-gpios` | Không | | Chân RST, khai báo active low |
| `backlight-gpios` | Không | | Điều khiển BL qua mạch cấp tải |
| `width`, `height` | Không | 320, 240 | Geometry, tối đa 320 |
| `x-offset`, `y-offset` | Không | 0, 0 | Lệch vùng nhớ GRAM khi ảnh lệch hoặc có sọc ở mép |
| `madctl` | Không | `0x60` | Hướng quét và RGB/BGR. `0x60` = MV + MX: ma trận 240×320 quay ngang |
| `invert-colors` | Không | tắt | Gửi `INVON` cho panel IPS hiện màu đảo |

Bản overlay dùng để tích hợp do M3 quản lý. [Overlay và pinout](../../kernel/overlays/README.md)

## Chạy thử trên Pi (G4)

```sh
sudo insmod project_lcd.ko
dmesg | grep project_lcd       # L01: thấy "panel init xong" và "/dev/project_lcd san sang"
ls -l /dev/project_lcd
sudo ./test_lcd                # chạy tất cả, hoặc: ./test_lcd colors pattern
sudo rmmod project_lcd         # L07: dmesg thấy "offline", màn hình tắt
```

Trước khi chạy test, dừng app và service đang giữ `/dev/project_lcd`. Ghi kết quả theo mẫu của test plan: ID, ngày, người chạy, board, kernel, commit, PASS/FAIL/NOT RUN.

## Cần chốt tại G2

| Hạng mục | Đề xuất của M4 | Cần ai duyệt |
|---|---|---|
| Errno khi mở bằng mode khác `O_WRONLY` | `EINVAL` | M4 + M5 |
| Tên property Device Tree | Bảng trên | M1 + M3 + M4 |
| Chân DC/RST/BL | `hardware_info.md` đề xuất BCM5/6/12, PDF bàn giao đề xuất RST = BCM24, DC = BCM25 (trùng nút SELECT/RETURN) | M1 + M3 + M4 |
| Geometry, `madctl`, offset, invert | 320×240, `0x60`, 0, tắt; kiểm bằng `test_lcd pattern` trên panel thật | M4 + M5 |
| SPI mode và clock | Mode 3, khởi đầu 10 MHz, tăng dần sau L05 | M1 + M4 |
| Mạch cấp BL | Không kéo dòng BL trực tiếp từ GPIO | M1 + M4 |

## Trạng thái kiểm chứng

| Hạng mục | Kết quả |
|---|---|
| Biên dịch module ARM64 | Đạt, không cảnh báo với `W=1`. Kernel `raspberrypi/linux` nhánh `rpi-6.18.y` commit `874e0b0` (6.18.70), `bcm2711_defconfig`, `aarch64-linux-gnu-gcc` 13.3.0. Chỉ là kiểm tra biên dịch: thiếu `Module.symvers` nên module này không dùng để nạp |
| Biên dịch built-in (`CONFIG_ELT_ST7789=y`) | Đạt trong cùng cây kernel trên |
| Biên dịch `test_lcd.c` | Đạt cho x86-64 và AArch64 với `-std=c17 -Wall -Wextra` |
| Overlay nháp | `dtc` biên dịch thành `.dtbo`. Chưa thử áp trên Pi |
| Bản 1.1: build cho kernel stock `6.18.65+rpt-rpi-v8` | Đạt, `W=1` không cảnh báo, 40/40 CRC symbol khớp |
| Bản 1.1: chạy `project_lcd.c` với panel ST7789 giả lập trên máy tính | Đạt, 80.000 khung khớp từng pixel, có chèn lỗi SPI. Không thay cho thử trên phần cứng |
| L01–L07 với bản 1.1 trên Pi | NOT RUN |
