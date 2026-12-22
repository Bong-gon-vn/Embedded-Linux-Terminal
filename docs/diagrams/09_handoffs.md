# Luồng bàn giao giữa các thành viên

## Dữ liệu để bắt đầu

```mermaid
flowchart TB
  A["M1 và M4 xác minh chân, điện áp và LCD"] --> DT["M3 và M4 chốt Device Tree và cấu hình LCD"]
  DT --> C["M1, M4, M5 rà giao ước nút và LCD"]
  C --> ABI["G2 xác minh pinout, geometry và chi tiết còn mở<br/>UAPI đã khóa từ Q09"]
```

Nhánh build chạy song song. M2 xác nhận quyền dùng Pi/USB và giao log boot stock, SSH. M3 dùng log để chốt đầu vào G1, rồi giao build context đã xác minh ở G3 cho M1 và M4.

## Giao phần đã làm cho M2

```mermaid
flowchart TB
  DR["M1 và M4 giao hai driver .ko<br/>kèm bằng chứng thử riêng bằng CLI"] --> A["Nhóm rà giao ước và thay đổi qua PR"]
  K["M3 giao Image, DTB, DTBO và module khớp release<br/>M5 giao app ARM64, bản SDL2 và kết quả test"] --> B["M2 kiểm bộ tệp và manifest"]
  A --> B
  B --> I["M2 triển khai và lấy log trên Pi dùng chung"]
  I --> R["Bản tích hợp, bộ quay lui và báo cáo"]
  I -->|Có lỗi| FIX["Chuyển evidence cho người phụ trách phần lỗi"]
```

Q14 đề xuất M2 điều phối lịch dùng Pi. Xác nhận quyền và lịch trước mỗi lượt.
