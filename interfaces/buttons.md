# Button Driver — UAPI v1 LOCKED

Nhấn **UP** thì app đọc được `0x01` từ `/dev/project_buttons` vì UP là **bit 0**. Giữ thêm **SELECT** thì đọc được `0x11`. Thứ tự cắm dây J1 xem ở [pinout thực tế](hardware.md#sáu-nút--j1).

## Byte trạng thái

| Bit | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|---|---|---|---|---|---|---|---|---|
| Nút | — | — | RETURN | SELECT | RIGHT | LEFT | DOWN | UP |

Snapshot là trạng thái ổn định hiện tại của sáu nút. Bit `1` nghĩa là nhấn, `0` là thả. Bit 6–7 luôn bằng 0. Snapshot đầu tiên gồm cả nút đang giữ. Nhiều lần nhấn hoặc thả giữa hai lượt đọc có thể gộp vào snapshot mới nhất.

## App gọi driver

| Thao tác | Hành vi |
|---|---|
| `open()` | Mở read-only, mỗi lần chỉ có một reader. Lần mở cạnh tranh trả `EBUSY`. |
| `read()` | `count = 1` trả ngay một byte, kể cả khi trạng thái chưa đổi. `count = 0` trả 0. Kích thước khác trả `EINVAL`. |
| `poll()` | Báo `POLLIN \| POLLRDNORM` nếu snapshot đầu chưa được đọc hoặc có generation mới. Khi thiết bị offline, báo `ERR/HUP`. |
| `close()` | Giải phóng phiên đọc. Driver phải xử lý an toàn nếu unbind khi fd vẫn mở. |

**App Pi hiện tại** gọi `read()` trong vòng lặp chính. `app_update()` so snapshot với lần trước để nhận phím vừa nhấn và tự xử lý lặp phím. Giao ước yêu cầu chờ thả nút đang giữ lúc mở hoặc sau resync. Mã M5 hiện chưa có bước chờ thả riêng cho hai trường hợp này. [Backend Pi](../application/platform/pi/pi_main.c) · [Lõi M5](../application/core/app.c)

## Chống dội và báo thay đổi

1. Nút thường hở nối GND, dùng pull-up nội và active-low. Overlay cung cấp sáu GPIO, driver đăng ký IRQ cả hai cạnh.
2. IRQ đặt lại lịch delayed work của nút. Worker đọc mức logic sau cửa sổ chống dội **20 ms**. Bản bàn giao M1 ngày 28/12 bỏ mẫu đọc nếu có cạnh ngắt mới trong lúc worker lấy mẫu.
3. Khi bit đổi, driver cập nhật snapshot và generation rồi đánh thức bên chờ. Driver chỉ đánh dấu đã đọc generation thực sự copy thành công. Nếu UP được thả trong lúc app đang copy snapshot «UP đang nhấn», `poll()` vẫn báo snapshot mới.

**Cần xác minh.** Bản source M1 ngày 28/12 nằm trong gói `M1_Final_Submission_20261228.zip`. Chưa xác nhận module đang nạp trên Pi được build từ source đó. M1 và M5 vẫn cần rà concurrency, unbind và resync theo B01–B10. [Overlay nút](../kernel/overlays/project-buttons-overlay.dts) · [Giao ước](../docs/phase0/08_INTERFACE_CONTRACTS.md) · [Kế hoạch kiểm thử](../docs/phase0/11_TEST_PLAN.md)
