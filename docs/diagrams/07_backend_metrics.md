# Backend và số liệu hệ thống

## Lõi ứng dụng dùng chung

```mermaid
flowchart TB
  UI["Menu và trạng thái màn hình"] --> EV["Vòng lặp và xử lý input"]
  EV --> GR["Đồ họa RGB565"]
  GR --> API["Platform API<br/>init, wait, state, present, metrics, time, shutdown"]
  API -->|Build bản Pi| PI["Pi backend trên ARM64 Linux"]
  API -->|Build bản desktop| DESK["Desktop backend trên x86-64"]
  PI --> P["Đọc nút qua poll/read 1 byte<br/>ghi cả khung hình vào /dev/project_lcd"]
  DESK --> D["SDL2 chuyển phím thành 6 bit trạng thái<br/>vẽ texture và xử lý mất focus/thoát"]
```

## Nguồn số liệu mỗi bản

```mermaid
flowchart TB
  PI["Pi backend"] --> L["API hệ thống Linux"]
  L --> CPU["CPU và RAM qua /proc/stat, /proc/meminfo<br/>Nhiệt độ và ổ đĩa qua thermal, statvfs"]
  L --> TM["Uptime và phiên bản qua /proc/uptime, uname<br/>Đồng hồ REALTIME/MONOTONIC"]
  CPU --> CHECK["Kiểm tra giá trị trước khi hiện lên UI"]
  TM --> CHECK
```

Desktop dùng adapter của host hoặc số liệu mô phỏng có nhãn. Cả hai backend đều báo dữ liệu nào hợp lệ. Kích thước khung hình Pi theo giao ước LCD. Với khổ dự kiến 320×240, một frame có 153.600 byte.
