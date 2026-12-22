# Phần cứng, Device Tree và driver

Ví dụ, pinout đề xuất nối **UP vào BCM 17, chân header 11**. Device Tree cung cấp GPIO đó cho Button Driver. Nếu nhóm đổi chân UP sau khi khảo sát, app vẫn đọc UP ở **bit 0**. [Pinout PROPOSED](../docs/hardware_info.md#pinout-đề-xuất) · [UAPI nút](buttons.md)

## Kết nối đã chốt (LOCKED)

Dùng hai Device Tree Overlay độc lập. Chuỗi `compatible` trong overlay phải khớp match table của driver. GPIO và chip select (CS) do controller driver của Linux quản lý. [Giao ước](../docs/phase0/08_INTERFACE_CONTRACTS.md) · [Thư mục overlay](../kernel/overlays/README.md)

| Thiết bị | `compatible` | Driver nhận gì | Tên tệp overlay dự kiến |
|---|---|---|---|
| Sáu nút | `elt,buttons` | GPIO descriptor và Linux IRQ cho cả hai cạnh | `project-buttons-overlay.dts` |
| LCD ST7789 | `elt,st7789` | Thiết bị SPI qua Linux SPI framework | `project-lcd-overlay.dts` |

Mỗi nút nối GND và có một GPIO input riêng, dùng pull-up (ưu tiên pull-up nội) và active-low. Sáu named GPIO properties phải khớp lookup của driver. Driver đọc trạng thái logic qua descriptor. Driver có thể dùng struct hoặc mảng descriptor trong C và xuất trạng thái qua bitmask `uint8_t` với vị trí bit cố định.

## Cần xác minh tại G2 (TBD)

- **LCD và SPI.** Xác minh SPI controller, mode, CS thực tế, max SPI frequency, geometry, thuộc tính và polarity của DC, reset và backlight. SPI0/CE0 đang ở mức **PROPOSED**. LCD chỉ ghi có thể bỏ MISO.
- **Binding.** Chốt tên property, phandle, pinctrl, polarity flags và SPI child `reg`/CS/frequency. Giao ước dự thảo yêu cầu driver chỉ công bố device node khi probe và khởi tạo thành công.
- **Tài nguyên.** Kiểm tra resolved DT, probe, pinmux và ownership khi có môi trường được phép. Kiểm tra GPIO đã được cấp và xung đột với spidev hoặc stock driver trên cùng CS. [Quan sát GPIO/SPI stock](../docs/hardware_info.md#gpio-spi-và-i2c-trước-khi-đấu-ngoại-vi)

## Bàn giao để chốt binding

| Bên bàn giao | Nội dung | Bên nhận |
|---|---|---|
| M1 Hardware | BCM và chân header, sơ đồ, nguồn và mức logic, nút, polarity/pull và GPIO ownership | M3 Device Tree, M4 LCD |
| M4 LCD | Model, geometry, offsets, SPI mode/CS/max clock, polarity của DC/RST/BL và init sequence | M1 Hardware, M3 Device Tree |
| M3 Device Tree | Overlay, `compatible`, tên property, thứ tự nút, pinctrl, SPI child `reg`, clock và cách xử lý xung đột | M1 Button Driver, M4 LCD Driver |

M1, M3 và M4 duyệt binding tại G2. [Thông tin phần cứng](../docs/hardware_info.md) · [Build kernel và Device Tree](../docs/software_n_tools.md#build-kernel-và-device-tree) · [Hạng mục còn mở](../docs/phase0/00_BASELINE.md#hạng-mục-còn-mở)
