# Device Tree overlays

Vị trí dự kiến cho hai overlay độc lập. Tên file dự kiến là `project-buttons-overlay.dts` và `project-lcd-overlay.dts`. Compatible đã chốt là `elt,buttons` và `elt,st7789`. Sáu nút dùng named GPIO properties. Tên property, phandle, pinctrl, polarity, SPI reg/CS và clock cụ thể được review ở G2 trước T11. [Hardware interface](../../interfaces/hardware.md)
