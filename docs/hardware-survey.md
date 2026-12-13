# Checklist khảo sát phần cứng

Dùng tại T01/T02/T03a/T03b. Ghi ngày, người khảo sát, board/module/USB ID và đường dẫn bằng chứng cho từng mục. Kết quả để trống đến khi có dữ liệu thật. Quyền dùng Pi và USB riêng là điều kiện mở T03b. Quyền EEPROM được xác nhận riêng nếu cần. [Gate](phase0/10_TASKS_GATES.md) · [Q01–Q15](phase0/13_TBD_RISKS.md)

| Mục | Owner | Phương pháp và bằng chứng | Kết quả thực tế | Xác minh |
|---|---|---|---|---|
| Pi model/revision/RAM | M2 | Đối chiếu nhãn và nhận dạng board/RAM từ stock OS khi được phép. Bàn giao M3 | | TBD |
| Adapter và nguồn | M2/M1 | Ghi model/định mức, kiểm trạng thái cấp nguồn. Đo nếu có thiết bị đo phù hợp | | TBD |
| EEPROM, BOOT_ORDER, USB boot | M2 | Kiểm tra cấu hình ở chế độ đọc. Ghi log cold boot và rootfs sau T03b. Giữ EEPROM nếu boot được | | NOT RUN |
| USB riêng và quyền sử dụng | M2 | Đối chiếu chủ sở hữu, model, serial, dung lượng, tình trạng, dữ liệu cần backup, lịch và quyền SSH | | TBD |
| OS stock, phân vùng và SSH | M2/M3 | Ghi release/image SHA256, stock kernel, layout/mount path, initramfs và SSH LAN/Wi-Fi | | NOT RUN |
| LCD model và datasheet | M1/M4 | Chụp đôi mặt/label, đối chiếu controller và breakout, ghi revision tài liệu và resolution | | TBD |
| LCD electrical và BL | M1/M4 | Đối chiếu VCC, I/O, rail, dòng/đấu BL và định mức của module. Ghi bằng chứng trước cấp điện | | TBD |
| Pinout LCD | M1/M4 | Đối chiếu VCC/GND/MOSI/SCLK/CS/DC/RST/BL với breakout, kiểm CS exposed hay tied. Ghi BCM và header | | TBD |
| Nút và pull-up | M1 | Kiểm sáu switch độc lập, sơ đồ tiếp điểm, GND, mức idle/pressed và pull-up nội | | TBD |
| SPI mode, init và timing | M4/M3 | Đối chiếu datasheet, rotation/offset, RGB/BGR, init sequence. Khi được phép, xác minh clock và waveform bằng dụng cụ phù hợp | | TBD |
| GPIO ownership và DT | M1/M3/M4 | Đối chiếu pinctrl, GPIO đã chiếm, SPI CS, base DT/overlay và xung đột spidev/stock driver | | TBD |
| Xác nhận từ giảng viên | M1/M4, cả nhóm phối hợp | Hỏi về custom cdev dùng GPIO/IRQ/SPI framework, mức truy vết đến bit và điều kiện nếu cần MMIO/kết hợp. Lưu phản hồi | | TBD |
