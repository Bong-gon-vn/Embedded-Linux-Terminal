# Kiến trúc hệ thống đầy đủ

## 1. Build trên máy phát triển

```mermaid
flowchart TB
  SRC["Mã nguồn và PR trong Git"]
  SRC --> K["Build chéo kernel và driver<br/>ARM64, Kbuild, Make, DTC"]
  SRC --> A["Build app bằng CMake"]
  A --> D["Bản desktop SDL2<br/>bàn phím, cửa sổ và số liệu mô phỏng"]
  K --> B["Bộ bàn giao theo manifest<br/>Image, DTB, DTBO, modules, app"]
  A --> B
  B --> U["M2 sao lưu và ghi đúng USB<br/>chuyển tệp bằng SCP khi cần"]
```

## 2. Khởi động Raspberry Pi

```mermaid
flowchart TB
  P["Nguồn 5 V và GND chung"] --> R["Boot ROM → EEPROM bootloader"]
  R --> F["USB FAT32<br/>firmware, config.txt, cmdline.txt"]
  F --> K["Nạp Image ARM64 và Device Tree<br/>kèm overlay nếu đã cấu hình"]
  K --> FS["Gắn USB rootfs ext4<br/>Raspberry Pi OS Lite, thư viện và module"]
  FS --> S["systemd và udev chuẩn bị dịch vụ và quyền"]
  K --> D["Kernel gắn hai driver qua Device Tree"]
  D --> V["Tạo device node khi driver sẵn sàng"]
  S --> RUN["Chạy app thủ công hoặc qua systemd<br/>user thường, group elt, quyền 0660"]
  V --> RUN
```

## 3. Khi bấm nút

```mermaid
flowchart TB
  I["Sáu nút active-low nối GND"] --> G["GPIO và IRQ controller của BCM2711"]
  G --> BD["Button Driver trong kernel<br/>IRQ, debounce, trạng thái u8 và wait queue"]
  BD --> V["VFS và character device<br/>poll/read trả trạng thái nút"]
  V --> APP["App C17 xử lý phím và vẽ lại"]
```

## 4. Khi app gửi hình mới

```mermaid
flowchart TB
  APP["App C17 vẽ vào framebuffer RGB565"]
  M["Số liệu từ /proc, /sys, statvfs và uname"] --> APP
  APP --> W["write gửi cả khung qua character device"]
  W --> LD["LCD Driver ST7789 trong kernel<br/>đặt vùng vẽ và chia lượt truyền"]
  LD --> S["SPI framework và controller driver<br/>spi_message, spi_transfer, MMIO"]
  LD --> GP["GPIO descriptor cho DC/RST"]
  S --> P["SPI controller BCM2711<br/>MOSI, SCLK, CS và FIFO"]
  P --> LCD["ST7789 ghi GRAM và hiển thị pixel"]
  GP --> LCD
```

Lõi ứng dụng dùng chung giữa Pi và SDL2. Pi backend gọi `poll/read/write` qua device file. ARM Cortex-A72 và RAM chạy kernel/app. Các đường IRQ và MMIO đi qua controller của Linux. [Chi tiết boot](../canvas/02_boot.canvas) · [Device API](../phase0/08_INTERFACE_CONTRACTS.md) · [Network Boot/NFS tạm hoãn](../canvas/12_network_optional.canvas)
