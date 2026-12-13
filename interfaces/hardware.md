# Hardware, Device Tree và Driver — LOCKED topology, TBD binding details

**LOCKED** Dùng hai Device Tree Overlay độc lập. Button `elt,buttons`, LCD `elt,st7789`, compatible khớp match table. Dự kiến `project-buttons-overlay.dts` và `project-lcd-overlay.dts` trong [kernel/overlays](../kernel/overlays/README.md). Button Driver lấy GPIO descriptor và IRQ, LCD Driver bind theo SPI framework. Các GPIO/CS thuộc quyền quản lý của controller driver Linux. M1/M3/M4 duyệt các binding cụ thể ở G2. [Contract gốc](../docs/phase0/08_INTERFACE_CONTRACTS.md)

| Bên bàn giao | Nội dung | Bên nhận |
|---|---|---|
| M1 Hardware | BCM + chân header, sơ đồ, nguồn/mức logic, nút, polarity/pull, GPIO ownership | M3 Device Tree, M4 LCD |
| M4 LCD | Model, geometry, offsets, SPI mode/CS/max clock, DC/RST/BL polarity và init sequence | M1 Hardware, M3 Device Tree |
| M3 Device Tree | Overlay, compatible strings, property names, thứ tự keys, pinctrl, SPI child `reg`, clock và xử lý xung đột | M1 Button Driver, M4 LCD Driver |

- **LOCKED** Sáu GPIO input cho switch độc lập nối GND, pull-up active-low (ưu tiên pull-up nội), sáu named GPIO properties. Descriptor cung cấp mức logic và ánh xạ sang Linux IRQ. Hai cạnh vật lý đều được xử lý. Tên property phải khớp lookup của driver. Struct/mảng descriptor có thể tổ chức dữ liệu riêng trong C. UAPI dùng bitmask `uint8_t` với bit cố định.
- **TBD** SPI controller/mode, chip select thật, max SPI frequency, thuộc tính DC/reset/backlight, polarity và geometry. Xác minh xung đột với spidev/stock driver trên cùng CS và GPIO đã được cấp. Driver chỉ công bố node khi probe và khởi tạo thành công theo contract dự thảo.
- **TBD** Tên property, phandle, pinctrl, polarity flags, SPI reg/CS/frequency và binding cụ thể. SPI0/CE0 là PROPOSED. MISO không bắt buộc cho LCD chỉ ghi. Kiểm tra resolved DT, probe, pinmux và quyền sở hữu tài nguyên khi có môi trường được phép.

[Pinout PROPOSED](../hardware/pinout.md) · [Hardware baseline](../docs/phase0/02_HARDWARE.md) · [Kernel/DT](../docs/phase0/04_KERNEL_BUILD.md) · [Q05–Q10](../docs/phase0/13_TBD_RISKS.md)
