# Thông tin phần cứng

Nguồn hiện hành cho linh kiện, thông số khảo sát, pinout và dữ liệu còn thiếu. **Đã quan sát** là dữ liệu của phiên khảo sát. **PROPOSED** là đề xuất. **TBD** là chưa xác minh. Stock USB boot ngày 18/12/2026 đã được xác minh. LCD, nút và kiểm thử đầy tải vẫn **NOT RUN**. [Môi trường phần mềm](software_n_tools.md) · [Tiến độ](progress.md)

## Linh kiện và dụng cụ

| Hạng mục | Tình trạng | Việc còn thiếu |
|---|---|---|
| Nguồn Pi | Có adapter | Kiểm nhãn, định mức, khả năng cấp nguồn thực tế và quyền/lịch dùng Pi |
| USB-A → USB-C | Có cáp | Kiểm công dụng và định mức. Cổng USB-C trên Pi 4 chủ yếu cấp nguồn |
| TFT | ST7789 2,8 inch theo inventory | Xác minh breakout, revision, pinout và geometry thật |
| Breadboard và jumper | Có | Kiểm số lượng, tiếp xúc và độ dài dây SPI |
| Tactile switch | Cần 6, tồn kho/model TBD | Xác minh chân, kiểu switch và xung đột GPIO |
| Thẻ SD recovery | Chưa ghi nhận thẻ riêng | Mượn nếu cần recovery |
| Dụng cụ đo | Đồng hồ vạn năng, logic analyzer nếu có | Xác minh nguồn, tín hiệu và timing |
| Ngoài MVP | AHT20/BMP280, INMP441, loa/module audio ghi là MAX98367, NEMA17 | Mã module audio chưa xác minh. Không nối motor trực tiếp GPIO |

## Laptop khảo sát

| Hạng mục | Bằng chứng |
|---|---|
| Host | AMD Ryzen 5 5600H, 6 nhân/12 luồng, 7.1 GiB RAM. |
| Ổ làm việc | Log ghi phân vùng ext4 100 GiB, khoảng 93 GiB khả dụng khi khảo sát, đã thử ghi. Workspace build tách khỏi repo. Các số này thuộc lần khảo sát |

## Board và CPU

| Hạng mục | Kết quả quan sát |
|---|---|
| Board | Raspberry Pi 4 Model B Rev 1.5, revision `c03115`, Sony UK, BCM2711, RAM vật lý 4 GB |
| Device Tree compatible | `raspberrypi,4-model-b`, `brcm,bcm2711` |
| CPU | ARM Cortex-A72 r0p3, 4 core, 1 thread/core, `aarch64`, hỗ trợ chế độ 32/64-bit, little-endian |
| Tần số và governor | 600–1800 MHz, `ondemand` |
| Cache | L1D 32 KiB/core, L1I 48 KiB/core, L2 1 MiB dùng chung |

Bảng revision chính thức xác nhận `c03115` tương ứng Pi 4B rev 1.5, 4 GB, Sony UK. [Raspberry Pi revision codes](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html#new-style-revision-codes)

## Snapshot hệ thống

| Hạng mục | Kết quả tại thời điểm khảo sát |
|---|---|
| RAM Linux | Tổng 3.7 GiB, dùng 184 MiB, trống 3.1 GiB, available 3.5 GiB, buff/cache 545 MiB |
| Swap và GPU | Swap 2 GiB, dùng 0, `zram0` active. `vcgencmd get_mem gpu` báo `gpu=76M` |
| Nhiệt độ và cờ throttling | CPU 35.0 °C, PMIC 31.1 °C, `vcgencmd get_throttled` báo `0x0` |
| Clock đo được | ARM 600169920 Hz, core 224964848 Hz, V3D 270606432 Hz |

**Chưa kiểm thử** stress, cấp nguồn đầy tải, công suất thực tế của adapter và benchmark Q07. LCD và sáu nút chưa được kết nối. Các số trên chỉ mô tả phiên khảo sát. [Kế hoạch benchmark](../tests/benchmark-plan.md)

## USB và kết nối vật lý đã quan sát

| Hạng mục | Kết quả quan sát |
|---|---|
| USB đã boot | Kingston DataTraveler 3.0, danh nghĩa 64 GB, Linux báo 57.7 GiB, VID:PID `0951:1666` |
| USB bus | 480 Mbps negotiated, `usb-storage`, VIA VL805/806 xHCI qua BCM2711 PCIe Bridge. Người dùng chấp nhận mức này |
| Ethernet trực tiếp | 1000 Mbps Full Duplex trong phiên khảo sát |

## GPIO, SPI và I2C trước khi đấu ngoại vi

GPIO0–27 được quan sát ở input mode.

| GPIO | Pull / level |
|---|---|
| 0–8 | pull-up / high |
| 9–13 | pull-down / low |
| 14 | no pull / low |
| 15 | pull-up / high |
| 16–27 | pull-down / low |

Có `/dev/gpiochip0`, `/dev/gpiochip1` và symlink `/dev/gpiochip4` → `gpiochip0`. Không thấy `/dev/spidev*` hoặc controller trong `/sys/class/spi_master/`, nên SPI chưa được kích hoạt trong baseline khảo sát. Không thấy `/dev/i2c-*`. Trạng thái từng I²C controller và quyền sở hữu GPIO còn cần kiểm riêng trước khi chốt pinout. GPIO0/1 dành cho ID EEPROM theo datasheet board. [Raspberry Pi 4 Model B datasheet](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008341-DS-1-raspberry-pi-4-datasheet#page=10)

## Pinout đề xuất

| Tín hiệu | BCM | Header | Ghi chú đề xuất |
|---|---:|---:|---|
| UP | 17 | 11 | Input, pull-up active-low |
| DOWN | 27 | 13 | Input, pull-up active-low |
| LEFT | 22 | 15 | Input, pull-up active-low |
| RIGHT | 23 | 16 | Input, pull-up active-low |
| SELECT | 24 | 18 | Input, pull-up active-low |
| RETURN | 25 | 22 | Input, pull-up active-low |
| SPI0 MOSI | 10 | 19 | Dữ liệu LCD |
| SPI0 MISO | 9 | 21 | LCD SDO → Pi |
| SPI0 SCLK | 11 | 23 | Clock |
| SPI0 CE0 | 8 | 24 | CS nếu module hỗ trợ |
| LCD DC | 5 | 29 | Command/data |
| LCD RST | 6 | 31 | Cực tính TBD |
| LCD BL | 12 | 32 | Điều khiển tùy chọn nếu phù hợp định mức, mạch cấp tải TBD |
| I²C SDA/SCL | 2/3 | 3/5 | Dự phòng, ngoài MVP |
| GND chung | — | Ví dụ 6 | Xác minh kết nối thực tế |
| LCD VCC | TBD | TBD | Theo datasheet module thực tế |

**PROPOSED.** BCM là số GPIO của SoC. Header là chân vật lý. Sáu nút độc lập nối GND, active-low, ưu tiên pull-up nội. Xác minh tiếp điểm của nút 4 chân, xung đột pinmux và overlay. SPI0/CE0 dự kiến. Sử dụng chung GND, ngắt nguồn khi đổi dây và kiểm tra rail nguồn trước khi đấu. GPIO không cấp 5 V hay dòng tải backlight trực tiếp.

## Checklist LCD

Đã có [PDF bàn giao ST7789 trên Pi 4B](../hardware/schematic/ST7789_Pi4B_Ban_giao_M1.pdf). Đây là phương án đấu nối và cấu hình khởi đầu. PDF đề xuất SPI0/CE0, SPI Mode 3, 10 MHz và khung dọc 240×320. M1/M4 đối chiếu nhãn và nguồn của module thật, cách cấp backlight và thông số panel trước khi dùng phương án này trên Pi.

- **Chân nút và LCD.** PDF đề xuất `RST = BCM24` (J8-18) và `DC = BCM25` (J8-22). Bảng pinout dự kiến trên trang này dùng BCM24/25 cho SELECT/RETURN. M1 chốt chân nút, rồi M1/M3/M4 thống nhất một bảng chân chung trước khi hàn hoặc khai báo overlay. [Bảng chân Pi chính thức](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html#pin-layout)
- **SDO trên layout 9 chân.** Nối LCD `SDO` qua chân mới cạnh `LED` trên cả hai hàng rào tới SPI0 MISO, tức BCM9 ở J8-21. Dùng bảng pinout trên trang này cho đường SDO khi đối chiếu PDF bàn giao cũ. M1/M4 xác minh module đưa SDO ra ngoài và mức tín hiệu tương thích logic 3,3 V của Pi. [Bảng chân Pi chính thức](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html#pin-functions)
- **Khung ảnh.** Dự án đã chọn hướng ngang và dự kiến 320×240. M4 kiểm rotation và offset trên panel thật, rồi xác nhận kích thước khung với M5. Backend Pi chịu trách nhiệm gửi byte cao trước theo giao ước RGB565. [Giao ước LCD](../interfaces/display.md)

Photograph front/back and labels; identify exact controller/module revision, actual active matrix 240×320 or other; glass orientation; RGB/BGR and color order; SPI 4-wire vs 3-wire, CS exposed/tied low, DC/RST and BL pins, regulator/level shifter presence, current limits. Datasheet ST7789 alone does not prove breakout wiring. Confirm supported supply and signal levels, max SPI frequency, timing, reset/sleep out/display on sequence, address offsets for rotation, SPI mode. M4 must test actual output, not assume one init array from Internet. If no MISO, cannot read chip ID reliably. No heavy current/backlight directly from GPIO. Use suitable backlight control transistor/circuit only if warranted. Keep grounds common and wire powered off. No powering motor/audio directly from pins.

## Xác minh và bàn giao

- M1/M4 chụp nhãn, xác nhận datasheet, sơ đồ, pin BCM/header, nguồn, mức logic và backlight. M2 xác nhận quyền/lịch dùng Pi, USB và backup. M1/M3/M4 đối chiếu pinout và giao ước trước khi chốt schematic/overlay ở G2.
- T01/T02 kiểm phụ kiện, điện áp, thông mạch và an toàn trước đấu ngoại vi. T03b dùng bộ Pi/USB đã xác nhận quyền. G4 kiểm độc lập nút và LCD, bắt đầu bằng SPI clock bảo thủ theo datasheet, lấy mẫu màu, góc và hiệu năng. Lưu ảnh và bản pinout được duyệt. [Giao ước Hardware/DT](../interfaces/hardware.md) · [Kế hoạch bench](../tests/benchmark-plan.md)

## Datasheet

| Tài liệu | Dùng để đối chiếu | Nguồn |
|---|---|---|
| BCM2711 ARM Peripherals | GPIO, pinmux, SPI và register mapping. Đối chiếu DT với board thực tế | [BCM2711 Peripherals](https://datasheets.raspberrypi.com/bcm2711/bcm2711-peripherals.pdf) |
| Raspberry Pi hardware | Header, thông tin board, EEPROM và USB boot | [Raspberry Pi hardware](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html) |
| ST7789 controller, bản tham khảo | RGB565, command set, reset/timing và địa chỉ panel. Xác nhận đúng revision controller | [ST7789 datasheet tham khảo](https://dl.espressif.com/dl/schematics/LCD_ST7789.pdf) |
| Breakout TFT 2,8 inch, TBD | Pinout, VCC/I/O, BL, CS, matrix, rotation/offsets và max SPI clock. M1/M4 bổ sung theo nhãn | [Q05–Q07](phase0/00_BASELINE.md#hạng-mục-còn-mở) |
| Tactile switch và adapter, TBD | Sơ đồ tiếp điểm, đặc tính bounce, thông số nguồn. M1 ghi model khi kiểm kê | [Linh kiện](#linh-kiện-và-dụng-cụ) |

Xem thêm [datasheet header Pi 4](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008341-DS-1-raspberry-pi-4-datasheet#page-10).
