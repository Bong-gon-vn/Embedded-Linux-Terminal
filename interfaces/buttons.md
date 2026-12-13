# Button Driver — UAPI v1 LOCKED

**LOCKED** Custom character device, sáu nút, GPIO descriptor qua DT Overlay, IRQ cả hai cạnh và State + Notification. Kernel giữ trạng thái ổn định và logical 1 = pressed, 0 = released. Mask một byte dùng vị trí bit cố định, độc lập C bit-field/union. Ứng dụng xử lý action, hold, repeat và resync. M1/M5 review chi tiết lifecycle/concurrency/unbind còn TBD ở G2. [Thiết kế driver](../docs/phase0/05_BUTTON_DRIVER.md) · [Contract gốc](../docs/phase0/08_INTERFACE_CONTRACTS.md)

## Snapshot và notification

| Bit | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|---|---|---|---|---|---|---|---|---|
| Tín hiệu | 0 | 0 | RETURN | SELECT | RIGHT | LEFT | DOWN | UP |

Một byte `u8`, bit `1` là nhấn theo nghĩa logic. Ví dụ `0x11` là UP + SELECT. Bit mapping độc lập với BCM pin. Các chuyển tiếp có thể được gộp thành snapshot mới nhất. Trạng thái ban đầu bao gồm nút đang giữ, app áp dụng chính sách tránh action giả.

| API | Hành vi LOCKED |
|---|---|
| `open()` | `/dev/project_buttons`, read-only; một reader, open thứ hai `EBUSY` |
| `read()` | `count=1` trả 1 byte snapshot, kể cả khi chưa có thay đổi. `count=0` trả 0. Kích thước còn lại trả `EINVAL` |
| `poll()` | `POLLIN \| POLLRDNORM` khi snapshot đầu chưa đọc hoặc generation mới hơn lần read thành công. Báo `ERR/HUP` khi thiết bị offline theo contract |
| `close()` | Giải phóng ngữ cảnh per-open. Vòng đời khi unbind phải an toàn với fd còn mở |

IRQ lên/xuống chỉ lên lịch delayed work. Worker đọc descriptor, lọc bounce rồi cập nhật bitmask và generation cùng nhau. Q08 khóa delayed work riêng từng nút, restart khi có cạnh mới, đọc logical state sau 20 ms mặc định và chỉ notify khi stable state đổi. M1 có thể tinh chỉnh sau khi đo. Q06 khóa pull-up, active-low và nối GND. Copy ra user space ngoài spinlock. Chỉ ack generation đã copy thành công để thay đổi đến trong lúc copy vẫn báo readable. Kiểm thử IRQ, đồng thời, copy lỗi, offline và resync theo [B01–B10](../docs/phase0/11_TEST_PLAN.md).
