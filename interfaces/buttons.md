# Button Driver — UAPI v1 LOCKED

Nếu chỉ nhấn **UP**, snapshot ổn định mà app đọc từ `/dev/project_buttons` là `0x01` vì **UP nằm ở bit 0**. Nếu giữ cả UP và SELECT, snapshot là `0x11`.

## Byte trạng thái

| Bit | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|---|---|---|---|---|---|---|---|---|
| Nút | — | — | RETURN | SELECT | RIGHT | LEFT | DOWN | UP |

Snapshot là một byte `u8` ghi trạng thái ổn định hiện tại. Bit bằng 1 nghĩa là đang nhấn, bằng 0 là đã thả. Bit 6 và 7 luôn bằng 0. Vị trí bit độc lập với chân BCM và cách C sắp xếp bit-field hay union.

Driver báo khi có thay đổi (State + Notification). Nhiều lần nhấn hoặc thả có thể gộp vào snapshot mới nhất. Snapshot đầu tiên gồm cả nút đang giữ. Với mỗi nút đang giữ lúc mở thiết bị, app chờ nút đó được thả rồi mới nhận thao tác từ nút đó. App tự xử lý action, hold, repeat và resync.

## App gọi driver

| Thao tác | Hành vi LOCKED |
|---|---|
| `open()` | Mở character device `/dev/project_buttons` ở chế độ read-only. Chỉ một reader. Lần mở thứ hai trả `EBUSY`. |
| `read()` | `count = 1` trả 1 byte snapshot ngay cả khi trạng thái chưa đổi. `count = 0` trả 0. Các kích thước khác trả `EINVAL`. |
| `poll()` | Báo `POLLIN \| POLLRDNORM` khi app chưa đọc snapshot đầu tiên hoặc có generation mới hơn lần đọc thành công gần nhất. Khi thiết bị offline, báo `ERR/HUP`. |
| `close()` | Giải phóng dữ liệu per-open. Driver phải xử lý an toàn khi unbind mà fd vẫn mở. |

## Driver lọc rung và báo thay đổi

1. Sáu nút dùng pull-up, active-low và nối GND (Q06). Driver lấy GPIO descriptor từ Device Tree Overlay. Cả cạnh lên và cạnh xuống đều tạo IRQ.
2. IRQ chỉ đặt lịch delayed work riêng cho nút đó. Mỗi cạnh mới đặt lại thời gian chờ. Worker đọc trạng thái logic qua descriptor sau 20 ms theo mặc định (Q08). M1 có thể chỉnh thời gian sau khi đo.
3. Khi trạng thái ổn định đổi, driver cập nhật bitmask và generation cùng nhau rồi báo app. Driver copy byte sang user space ngoài spinlock, chỉ đánh dấu đã đọc generation copy thành công. Nếu UP được thả trong lúc copy snapshot «UP đang nhấn», lần thả vẫn được báo.

**TBD tại G2.** M1 và M5 review chi tiết lifecycle, concurrency và unbind. B01–B10 bao gồm IRQ, đồng thời, copy lỗi, offline và resync. [Kiến trúc](../docs/architecture.md#nguyên-tắc-triển-khai) · [Giao ước](../docs/phase0/08_INTERFACE_CONTRACTS.md) · [Kế hoạch kiểm thử](../docs/phase0/11_TEST_PLAN.md)
