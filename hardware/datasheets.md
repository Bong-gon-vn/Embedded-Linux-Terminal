# Datasheet và tài liệu kỹ thuật

| Tài liệu | Dùng để đối chiếu | Nguồn |
|---|---|---|
| BCM2711 ARM Peripherals | GPIO, pinmux, SPI và register mapping. Đối chiếu DT với board thực tế | [BCM2711 Peripherals](https://datasheets.raspberrypi.com/bcm2711/bcm2711-peripherals.pdf) |
| Raspberry Pi hardware | Header, thông tin board, EEPROM và USB boot | [Raspberry Pi hardware](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html) |
| ST7789 controller, bản tham khảo | RGB565, command set, reset/timing và địa chỉ panel. Xác nhận đúng revision controller | [ST7789 datasheet tham khảo](https://dl.espressif.com/dl/schematics/LCD_ST7789.pdf) |
| Breakout TFT 2,8 inch, TBD | Pinout, VCC/I/O, BL, CS, matrix, rotation/offsets và max SPI clock. M1/M4 bổ sung theo nhãn | [Q05–Q07](../docs/phase0/13_TBD_RISKS.md) |
| Tactile switch và adapter, TBD | Sơ đồ tiếp điểm, đặc tính bounce, thông số nguồn. M1 ghi model khi kiểm kê | [BOM](bom.md) |

Ghi exact label/revision của breakout và tài liệu đã xác minh trong [checklist khảo sát](../docs/hardware-survey.md).

Tài liệu kernel, Device Tree, GPIO descriptor và SPI framework nằm trong [danh mục tham khảo Phase 0](../docs/phase0/14_REFERENCES.md).
