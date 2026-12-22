# Luồng đọc và báo trạng thái nút

## Nhấn UP và giữ

```mermaid
flowchart TB
  A["App mở thiết bị và read 1 byte ban đầu<br/>0x00 nếu chưa có nút nhấn"] --> P["App gọi poll và chờ"]
  U["Người dùng nhấn UP<br/>GPIO xuống thấp, tiếp điểm có thể rung"] --> I["Driver nhận IRQ mỗi cạnh<br/>đặt lại delayed work rồi thoát IRQ handler"]
  I --> D["Qua cửa sổ debounce<br/>đọc GPIO và công bố trạng thái 0x01"]
  P --> W["Driver đánh thức wait queue<br/>poll báo có dữ liệu"]
  D --> W
  W --> R["read trả 0x01<br/>chỉ đánh dấu phiên bản đã sao chép thành công"]
  R --> H["App xử lý UP và đặt mốc giữ phím<br/>dùng đồng hồ monotonic"]
  H --> T["App chờ tiếp bằng poll có timeout"]
  T --> X["Đến hạn thì lặp nếu UP vẫn được giữ<br/>bỏ qua các nhịp đã lỡ"]
```

## Nhả UP hoặc app đang bận

```mermaid
flowchart TB
  REL["Nhả UP, GPIO lên cao"] --> IRQ["IRQ và delayed work lọc rung"]
  IRQ --> STATE["Driver công bố 0x00 và đánh thức app"]
  STATE --> READ["App đọc 0x00 và dừng lặp"]
  BUSY["App đang bận gửi khung hình qua SPI"] --> COAL["Các lần nhấn và nhả chỉ cập nhật trạng thái hiện tại<br/>thông báo có thể gộp"]
  COAL --> SYNC["Khi chạy tiếp, app đọc lại trạng thái mới nhất"]
  SYNC --> STOP["Giữ phím thì chờ nhả trước khi nhận thao tác mới"]
```

Giữ nút ở cùng một mức không tạo thêm chuyển trạng thái ổn định. Driver giữ snapshot (ảnh chụp trạng thái hiện tại). App xử lý giữ và lặp.
