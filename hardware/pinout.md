# Pinout dự kiến — số chân PROPOSED

Sáu switch độc lập nối GND, active-low, ưu tiên pull-up nội. Bảng chỉ dự trù số chân. SPI0/CE0 là PROPOSED, CS/DC/RST/BL theo module. LCD chỉ ghi không yêu cầu MISO. Bảng dùng hai hệ đánh số BCM và chân vật lý trên header Pi 4. Mapping và thông số vật lý của Q05–Q08 vẫn cần xác minh. Chỉ dùng bảng đã được M1/M3/M4 rà soát và đối chiếu module thật để chốt schematic và overlay. [Hardware baseline](../docs/phase0/02_HARDWARE.md) · [Giao ước Hardware/DT](../interfaces/hardware.md)

| Tín hiệu | BCM | Header | Ghi chú đề xuất |
|---|---:|---:|---|
| UP | 17 | 11 | Input, pull-up active-low |
| DOWN | 27 | 13 | Input, pull-up active-low |
| LEFT | 22 | 15 | Input, pull-up active-low |
| RIGHT | 23 | 16 | Input, pull-up active-low |
| SELECT | 24 | 18 | Input, pull-up active-low |
| RETURN | 25 | 22 | Input, pull-up active-low |
| SPI0 MOSI | 10 | 19 | Dữ liệu LCD |
| SPI0 SCLK | 11 | 23 | Clock |
| SPI0 CE0 | 8 | 24 | CS nếu module hỗ trợ |
| LCD DC | 5 | 29 | Command/data |
| LCD RST | 6 | 31 | Cực tính TBD |
| LCD BL | 12 | 32 | Điều khiển tùy chọn nếu phù hợp định mức, mạch cấp tải TBD |
| I²C SDA/SCL | 2/3 | 3/5 | Dự phòng, ngoài MVP |
| GND chung | — | Ví dụ 6 | Xác minh kết nối thực tế |
| LCD VCC | TBD | TBD | Theo datasheet module thực tế |

Kiểm tra pinmux, chip select và xung đột với overlay hiện hữu. Xác minh mức logic, nguồn và backlight trước khi cấp điện. [Checklist phần cứng](../docs/phase0/02_HARDWARE.md)
