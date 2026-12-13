# 02 — Hardware (M1 chủ trì; M4 phối hợp)

Xem [checklist khảo sát phần cứng](../hardware-survey.md) để ghi dữ liệu thực tế. P0 giữ backlight luôn bật nếu module và nguồn cho phép, PWM ngoài phạm vi bắt buộc. Sáu tactile switch độc lập active-low nối GND, ưu tiên pull-up nội. CS/DC/RST/BL phụ thuộc module. MISO không bắt buộc cho LCD chỉ ghi. SPI0/CE0 vẫn PROPOSED.

## Inventory

| Thành phần | Tình trạng | Ghi chú |
|---|---|---|
| Raspberry Pi 4 Model B | một board dùng chung bạn cùng nhóm | BCM2711 Cortex-A72; RAM/revision/EEPROM TBD |
| USB flash 64 GB | có | project storage; xác nhận USB boot compatibility |
| Nguồn Pi | có adapter | kiểm tra đúng chuẩn Pi và dòng; không cấp nguồn ngược từ laptop |
| USB-A → USB-C cable | có | không mặc định dùng để truyền dữ liệu/flash USB boot; USB-C Pi 4 chủ yếu nguồn |
| TFT ST7789 2.8 inch | có | module/label/pinout/resolution chưa xác minh; không coi mọi ST7789 giống nhau |
| Breadboard, jumper | có | kiểm tra tiếp xúc; giữ dây SPI ngắn |
| 6 tactile buttons độc lập | tồn kho/model TBD | 4 hướng + select + return, ưu tiên 6 switch độc lập |
| AHT20+BMP280 | có, later | I2C, không MVP |
| INMP441, module audio MAX98367 (tên chưa xác minh), loa | có, no audio | không dùng; xác nhận model nếu phát triển sau |
| NEMA17 | có, ngoài phạm vi | không kết nối trực tiếp GPIO; thiếu driver |
| SD card riêng | không có theo trao đổi | USB-first; nếu EEPROM không hỗ trợ cần phương án mượn SD recovery |

## GPIO map đề xuất — KHÔNG PHẢI SƠ ĐỒ ĐẤU CHÍNH THỨC

| Signal | BCM | Header pin | Direction | Note |
|---|---:|---:|---|---|
| UP | 17 | 11 | input | pull-up active-low |
| DOWN | 27 | 13 | input | same |
| LEFT | 22 | 15 | input | same |
| RIGHT | 23 | 16 | input | same |
| SELECT | 24 | 18 | input | same |
| RETURN | 25 | 22 | input | same |
| SPI0 MOSI | 10 | 19 | output | LCD serial data |
| SPI0 SCLK | 11 | 23 | output | hardware clock |
| SPI0 CE0 (PROPOSED) | 8 | 24 | output | CS if supported |
| LCD DC | 5 | 29 | output | command/data |
| LCD RST | 6 | 31 | output | reset, verify polarity |
| LCD BL | 12 | 32 | optional output | ONLY logic control if rated; otherwise appropriate separate circuit |
| I2C SDA/SCL reserved | 2/3 | 3/5 | bus | future sensors, not enabled by project yet |
| GND | — | e.g. 6 | common | ground connection verified |
| LCD VCC | TBD | TBD | supply | actual module datasheet, not blindly assume 3.3/5V |

GPIO BCM numbering ≠ physical pin numbering. Pinout can change; M1 and M4 validate before M3 freezes overlay. Avoid GPIO0/1 HAT reserved unless explicitly justified. Check no pin conflicts with existing system overlay, SPI0, reserved peripherals. Button switch to GND with pull-up, no direct 5V on GPIO. On 4-pin tactile switch check which terminals are internally common. On press physical level low but logical descriptor (active-low) returns 1. External pull-up optional based on real wiring/noise, not double count active-low inversion in driver. Hardware debounce possible; baseline software delayed work, hardware debounce if supported and tested.

## LCD checklist

Photograph front/back and labels; identify exact controller/module revision, actual active matrix 240×320 or other; glass orientation; RGB/BGR and color order; SPI 4-wire vs 3-wire, CS exposed/tied low, DC/RST and BL pins, regulator/level shifter presence, current limits. Datasheet ST7789 alone does not prove breakout wiring. Confirm supported supply and signal levels, max SPI frequency, timing, reset/sleep out/display on sequence, address offsets for rotation, SPI mode. M4 must test actual output, not assume one init array from Internet. If no MISO, cannot read chip ID reliably. No heavy current/backlight directly from GPIO. Use suitable backlight control transistor/circuit only if warranted. Keep grounds common and wire powered off. No powering motor/audio directly from pins.

## Nghiệm thu phần cứng ngoại vi

T01/T02 xác minh pinout, VCC, BL và an toàn trước đấu ngoại vi. T03b stock USB boot dùng Pi và USB riêng đã xác nhận quyền, có thể chạy trước khi hoàn thành pinout LCD/nút và trước G1/G2. Geometry và binding dùng trong contract cần xác minh tại G2, kết quả vật lý được kiểm thử ở G4.

1. Inventory + label photo + exact datasheets captured, Pi owned/shared usage permitted.
2. Schematic in EasyEDA Web (KiCad alternative), BOM, pinout with header and BCM, power domains; all owners review.
3. Power off before rewire; check continuity/shorts; verify supply rail and common ground before attach.
4. Boot stock OS, check pin ownership/pinctrl and voltage, verify each switch idle/pressed. Do not use competing GPIO tools while custom driver owns pins.
5. Verify LCD with independent driver test after configuration. Start conservative clock from datasheet; capture colors, corners, test pattern; measure performance.
6. Freeze wiring rev; update overlay and hardware interface doc. Take photo and record pinout/timing, not just screenshot of design. Stop if unsafe voltage, unclear BL/VCC, or pin conflict.

## Outputs

hardware/schematic/, hardware/pinout.md, hardware/bom.md, hardware/datasheets.md, tests/hardware/ evidence, hardware interface sign-off. These paths are target repo design, not present hardware files yet.
