# Kiến trúc hệ thống

Baseline lấy Raspberry Pi 4 Model B, ARM64, Raspberry Pi OS Lite ARM64 Stable với initramfs mặc định và USB boot làm đích. Tầng driver chạy bên trong kernel. Ứng dụng chạy trong user space. [Baseline và ADR](phase0/00_BASELINE.md) · [Thiết kế tổng thể](phase0/01_ARCHITECTURE.md)

| Tầng | Vai trò | Chi tiết |
|---|---|---|
| Hardware, M1 | Sáu nút, GPIO/IRQ, SPI và panel ST7789 | [Hardware](phase0/02_HARDWARE.md) · [Pinout PROPOSED](../hardware/pinout.md) |
| Boot, M2 | Boot ROM và EEPROM chọn USB, firmware nạp kernel/DT, kernel mount rootfs, systemd quản lý service | [Boot và deployment](phase0/03_BOOT_DEPLOYMENT.md) |
| Kernel, M3 | ARM64, pinctrl, GPIO/IRQ, SPI subsystem, hai Device Tree Overlay độc lập và Kbuild | [Kernel và DT](phase0/04_KERNEL_BUILD.md) |
| Drivers, M1/M4 | Character devices tùy chỉnh. Nút dùng GPIO descriptor và IRQ cả hai cạnh. LCD dùng SPI framework và Full Frame | [Button Driver](phase0/05_BUTTON_DRIVER.md) · [LCD Driver](phase0/06_LCD_DRIVER.md) |
| Application, M5 | Core C17, graphics tự viết, event loop và backends Pi/SDL2 | [Application](phase0/07_APPLICATION.md) |

## Luồng và ranh giới

- Startup của hệ thống hoàn chỉnh đi từ bootloader qua kernel/DT và rootfs đến probe driver, device nodes rồi ứng dụng. Stock USB boot T03b kiểm nền tảng OS trên USB riêng trước G1/G2, sau xác nhận quyền tại T03a. Đích LOCKED gồm systemd và chạy thủ công. App non-root, group `elt`, udev `0660`, device dependency + bounded retry và `Restart=on-failure` đã khóa. Giá trị timeout/rate-limit và cấu hình unit cụ thể còn TBD. [Luồng boot](diagrams/02_boot.mmd)
- Runtime đi từ trạng thái vật lý của nút qua IRQ, debounce và snapshot sang core ứng dụng. Core vẽ RGB565. Pi backend chuyển frame thành wire format đã khóa và gửi qua character device đến LCD Driver/SPI. Desktop backend mô phỏng trạng thái, timing ứng dụng và hiển thị bằng SDL2. [Button IRQ](diagrams/03_button_irq.mmd) · [Button sequence](diagrams/04_button_sequence.mmd) · [LCD](diagrams/05_lcd.mmd) · [Ứng dụng](diagrams/06_application.mmd) · [Backend và metrics](diagrams/07_backend_metrics.mmd)
- Build và bàn giao gắn source/config/toolchain/build context với Image, DTB, DTBO, modules và ứng dụng. Module được kiểm thử trước built-in. [Build module](diagrams/08_build_module.mmd) · [Bàn giao](diagrams/09_handoffs.mmd)
- Q09 đã khóa Button bitmask/snapshot/poll generation và LCD synchronous RGB565 Full Frame, high byte first, mở độc quyền và lỗi chuẩn. Geometry/pinout và chi tiết binding/lifecycle còn TBD tại G2. Hai compatible Q10 là `elt,buttons` và `elt,st7789`. [Interface Contract v1](phase0/08_INTERFACE_CONTRACTS.md)

Xem [sơ đồ hệ thống](diagrams/01_system.mmd), [gate](diagrams/10_gates.mmd), [truy vết đến thanh ghi](diagrams/11_register_learning.mmd), [Network Boot/NFS tham khảo (DEFERRED)](diagrams/12_network_optional.mmd) và [toàn bộ Mermaid nhúng Markdown](phase0/15_DIAGRAMS.md).
