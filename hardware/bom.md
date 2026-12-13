# BOM Phase 0

Tình trạng dựa trên inventory trong handoff. M1 và M4 kiểm kê ở T01 và xác minh điều kiện an toàn ở T02 trước khi đấu ngoại vi. Thông số ảnh hưởng hardware/DT hoặc LCD UAPI được rà tại G2. [Nguồn inventory](../docs/phase0/02_HARDWARE.md)

| Linh kiện | Số lượng / tình trạng ghi nhận | Cần xác minh |
|---|---|---|
| Raspberry Pi 4 Model B | 1 board dùng chung | Revision, RAM, bootloader EEPROM, quyền và lịch sử dụng |
| USB flash 64 GB | Có | Model/serial, dữ liệu cần backup, khả năng USB boot |
| Adapter nguồn Pi | Có | Định mức theo board và tải thực tế |
| Cáp USB-A → USB-C | Có | Công dụng và định mức, dùng Ethernet cho luồng SSH dự kiến |
| TFT ST7789 2,8 inch | Có theo inventory | Label, revision, VCC, I/O, BL, CS, pinout, geometry và offsets |
| Breadboard và jumper | Có | Số lượng, tiếp xúc và độ dài dây SPI |
| Tactile switch độc lập | Cần 6, tồn kho TBD | Loại, bố trí chân, pull-up nội ưu tiên và test debounce 20 ms mặc định |
| Thẻ SD recovery riêng | Chưa ghi nhận trong inventory | Khả năng mượn nếu phương án recovery cần |

M2 xác minh board, adapter, USB và các quyền tại T03a. M1/M4 xác minh LCD, điện áp/logic và BL trước khi đấu. [Checklist](../docs/hardware-survey.md)

AHT20/BMP280, INMP441, loa/module audio và NEMA17 nằm ngoài BOM MVP. Mã module audio trong handoff còn TBD. [Phạm vi](../docs/phase0/00_BASELINE.md)
