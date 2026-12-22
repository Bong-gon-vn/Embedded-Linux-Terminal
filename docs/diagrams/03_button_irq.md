# Luồng lọc rung tiếp điểm của nút

## Từ chân GPIO đến trạng thái ổn định

```mermaid
flowchart TB
  SW["Nút nối hoặc ngắt GND<br/>pull-up 3,3 V, active-low"] --> PIN["Mức GPIO ở bit GPLEV"]
  PIN --> DET["GPIO phát hiện cạnh lên hoặc xuống"]
  DET --> IC["IRQ controller và CPU nhận ngắt"]
  IC --> CORE["irqchip chuyển ngắt đến IRQ handler"]
  DT["Overlay elt,buttons<br/>sáu thuộc tính GPIO, pinctrl còn TBD"] --> CORE
  CORE --> ISR["IRQ handler đặt lại delayed work cho nút đó<br/>thoát ngay"]
  ISR --> WORK["Hết thời gian debounce<br/>mặc định ban đầu 20 ms"]
  WORK --> SAMPLE["Đọc GPIO descriptor và kiểm tra mốc lấy mẫu"]
  SAMPLE --> STALE{"Có cạnh mới trong lúc lấy mẫu?"}
  STALE -->|Có| ISR
  STALE -->|Không| DIFF{"Trạng thái ổn định có đổi?"}
  DIFF -->|Không| NONE["Giữ trạng thái hiện tại"]
  DIFF -->|Có| UPDATE["Cập nhật trạng thái u8 và generation dưới khóa"]
  UPDATE --> WAKE["Công bố dữ liệu rồi đánh thức wait queue"]
```

## Từ driver đến ứng dụng

```mermaid
flowchart TB
  WAIT["App gọi poll với timeout"] --> P["Driver đăng ký poll_wait rồi kiểm generation chưa đọc"]
  P -->|Có dữ liệu| R["App gọi read để lấy 1 byte trạng thái"]
  R --> S["Driver lấy snapshot, nhả spinlock rồi copy_to_user"]
  S --> ACK["Chỉ ghi nhận generation đã sao chép thành công"]
  ACK --> C["App so sánh cũ và mới<br/>đọc lại snapshot nếu vừa bị khựng"]
  P -->|Hết thời gian chờ| T["App kiểm hạn giờ monotonic"]
  C --> T
  T --> A["Xử lý nhấn/thả/giữ/lặp<br/>bỏ thao tác đã lỡ và cập nhật UI"]
  A --> WAIT
```
