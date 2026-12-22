# Vòng lặp ứng dụng

```mermaid
flowchart TB
  START["Khởi tạo backend, đồ họa và app"] --> INIT["Đọc trạng thái ban đầu<br/>chờ nhả các phím đang giữ"]
  INIT --> NEXT["Tính hạn monotonic tiếp theo<br/>refresh, timer, lặp phím và số liệu"]
  NEXT --> WAIT["wait_input(timeout)<br/>Pi dùng poll, desktop dùng SDL2"]
  WAIT --> EVENT{"Kết quả chờ"}
  EVENT -->|Có input| READ["Đọc snapshot hiện tại"]
  EVENT -->|Hết thời gian| TIMER["Kiểm tra các mốc giờ ở mỗi vòng"]
  EVENT -->|Thoát| END["Đóng thiết bị và tài nguyên"]
  EVENT -->|Lỗi| ERR["Ghi log rồi thử lại có giới hạn hoặc dừng"]
  ERR -->|Thử lại| INIT
  ERR -->|Dừng| END
  READ --> RESYNC{"Vừa bị khựng hoặc đổi màn?"}
  RESYNC -->|Có| DROP["Đồng bộ trạng thái và chờ nhả phím đang giữ"]
  RESYNC -->|Không| DELTA["So sánh cũ/mới và ghi thời điểm nhấn/thả"]
  DROP --> TIMER
  DELTA --> TIMER
  TIMER --> POLICY["Áp dụng giữ/lặp cho bốn hướng<br/>500 ms rồi mỗi 33 ms theo mặc định"]
  POLICY --> UI["Menu, theo dõi hệ thống, đồng hồ hoặc kiểm tra phần cứng<br/>giữ RETURN 2 giây để thoát Hardware Test"]
  UI --> DIRTY{"Màn hình cần vẽ lại?"}
  DIRTY -->|Không| NEXT
  DIRTY -->|Có| DRAW["Vẽ framebuffer mới nhất"]
  DRAW --> PRESENT["present(frame)<br/>Pi ghi đồng bộ, SDL2 vẽ cửa sổ"]
  PRESENT -->|Thành công| NEXT
  PRESENT -->|Lỗi| ERR
```
