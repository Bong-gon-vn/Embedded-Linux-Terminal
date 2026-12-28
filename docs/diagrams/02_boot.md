# Luồng khởi động Raspberry Pi

```mermaid
flowchart TB
  P["Cấp nguồn"] --> R["Boot ROM trong BCM2711"] --> E["EEPROM bootloader"]
  E --> O["BOOT_ORDER chọn thiết bị khởi động"]
  O --> U["Phân vùng boot FAT32 trên USB"]
  U --> F["Firmware start4.elf và fixup4.dat<br/>đọc config.txt và cmdline.txt"]
  F --> DT["Chuẩn bị DTB và áp dụng overlay đã cấu hình"]
  F --> I["Nạp Image ARM64<br/>dùng initramfs theo cấu hình OS"]
  DT --> K["Kernel khởi tạo bộ nhớ, bus và driver"]
  I --> K
  K --> EXT["Gắn rootfs ext4 trên USB"]
  EXT --> PID["systemd chạy ở PID 1"]
  EXT --> MOD["Module trong /lib/modules theo kernel release"]
  K --> DR["Driver built-in probe hoặc nạp module"]
  MOD --> DR
  DR --> DEV["udev cấp quyền device node<br/>group elt, 0660"]
  PID --> SVC["Chạy tay hoặc qua systemd<br/>thử lại có giới hạn khi thiết bị chưa sẵn sàng"]
  DEV --> SVC
  SVC --> APP["App chạy trong user space"]
```

Ở lượt T03b, nhóm ghi phiên bản OS/kernel, phân vùng gắn và kết quả SSH làm đầu vào G1. Nếu bản tự build lỗi, giữ log và quay về bộ config, Image, DTB và module đã chạy tốt. [Lưu ý khi boot](../../boot/boot-guide.md) · [Network Boot/NFS tạm hoãn](../canvas/12_network_optional.canvas)
