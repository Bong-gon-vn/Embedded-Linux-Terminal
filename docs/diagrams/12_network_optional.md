# Network Boot và NFS (tạm hoãn)

```mermaid
flowchart TB
  subgraph USB["Luồng USB của bản demo"]
    E["EEPROM bootloader"] --> F["Đọc tệp khởi động trên USB"]
    F --> K["Nạp Linux kernel vào RAM"]
    K --> R["Gắn rootfs ext4 từ USB"]
    R --> A["systemd khởi động ứng dụng"]
  end
```

```mermaid
flowchart TB
  subgraph NET["Q15 — Chỉ tham khảo"]
    N["EEPROM bootloader thử boot qua mạng"] --> DHCP["DHCP / dnsmasq cấp IP và thông tin boot"]
    DHCP --> T["TFTP cung cấp kernel và Device Tree"]
    T --> LK["Linux kernel chạy trong RAM"]
    LK -->|Nếu cấu hình NFS root| NF["NFS server cung cấp rootfs ARM64 dành cho Pi"]
    LK -->|Nếu dùng USB root| UR["Gắn rootfs từ USB"]
    NF --> RUN["systemd và ứng dụng"]
    UR --> RUN
  end
```

Nạp kernel qua mạng và gắn rootfs qua NFS là hai việc độc lập. Nếu dùng NFS root, server phải duy trì kết nối trong khi Pi chạy. Phần Q15 nằm ngoài các mốc nghiệm thu hiện tại. Mạng thử nghiệm phải được phép và tách khỏi mạng trường.
