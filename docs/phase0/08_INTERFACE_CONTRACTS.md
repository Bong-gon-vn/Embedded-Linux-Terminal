# 08 — Giao tiếp giữa các thành phần

Mỗi giao ước ghi **bên nào gửi, bên kia nhận gì và xử lý lỗi ra sao**. Ví dụ, app chỉ cần biết bit 0 nghĩa là nút UP. Chân GPIO nào nối với UP do cấu hình phần cứng quyết định.

## UAPI-BUTTON v1 — LOCKED

**App đọc trạng thái nút qua `/dev/project_buttons`.** UAPI là giao diện app dùng để nói chuyện với driver qua hệ điều hành.

| Thao tác | Quy tắc                                                                                                                                                                                                                                           |
| -------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Mở       | Một phiên đọc độc lập, `O_RDONLY \| O_CLOEXEC`. Có trạng thái ban đầu. App bỏ qua thao tác của nút đã bị giữ lúc mở.                                                                                                                              |
| `read()` | Đọc ngay **1 byte** trạng thái ổn định, thành công trả 1. Yêu cầu 0 byte trả 0. Kích thước khác 0 hoặc 1 báo `EINVAL`.                                                                                                                            |
| `poll()` | Báo đọc được (`POLLIN/POLLRDNORM`) khi chưa đọc trạng thái ban đầu hoặc có thay đổi kể từ lần đọc thành công. Chỉ đánh dấu đã đọc bản trạng thái thực sự trả về. Thay đổi xảy ra trong lúc đọc vẫn được báo. Nếu thiết bị offline, báo `ERR/HUP`. |

Bit 0–5 lần lượt là **UP, DOWN, LEFT, RIGHT, SELECT, RETURN**. Bit 6–7 luôn bằng 0. Giá trị 1 nghĩa là đang nhấn. Ví dụ, `0x11` là UP + SELECT. Byte này giữ trạng thái hiện tại. App tự xử lý giữ và lặp phím. Khi đóng fd, driver giải phóng phiên đọc. `O_NONBLOCK` và file offset không đổi cách đọc snapshot.

## UAPI-LCD v1 — LOCKED semantics, geometry TBD

**App gửi một khung hình qua `/dev/project_lcd`.** Một phiên ghi độc lập, `O_WRONLY \| O_CLOEXEC`.

- Mỗi pixel là RGB565, 2 byte và gửi byte cao trước. Gửi theo hàng từ góc trên trái, không kèm header hay padding. Khổ ngang **320×240 là dự kiến**, tương ứng 153.600 byte nếu panel được xác minh đúng khổ.
- `write(0 byte)` trả 0 và **không phát SPI**. Kích thước dương sai báo `EINVAL`. Với khung hợp lệ, driver chờ truyền xong rồi trả đủ số byte hoặc báo lỗi. Nếu gặp lỗi hoặc ghi thiếu, app phục hồi rồi gửi lại cả khung khi an toàn.
- Driver tự chia các đoạn truyền SPI bên trong. Màn hình có thể đổi một phần nếu bus lỗi giữa chừng. Kiểm màu và góc bằng hình mẫu trên panel.

## Lỗi và quyền truy cập

| Tình huống | Cách app xử lý |
|---|---|
| Thiếu thiết bị hoặc offline (`ENOENT`, `ENODEV`, `ERR/HUP`) | Đóng fd nếu đang mở, thử lại có giới hạn hoặc dừng. |
| Thiết bị đang bận (`EBUSY`) | Dừng app/service trước khi chạy test độc lập. |
| Sai kích thước hoặc vùng nhớ (`EINVAL`, `EFAULT`) | Sửa lời gọi. Copy lỗi giữ thông báo nút hoặc không phát SPI. |
| Chờ bị ngắt (`EINTR`) | Tính lại thời gian chờ bằng đồng hồ monotonic, thử tiếp nếu còn chạy. |
| Thiếu quyền (`EACCES`, `EPERM`) | Kiểm tra cấu hình udev và group `elt`. App chạy non-root với quyền `0660`. |

G2 còn rà trường hợp đọc đồng thời và ngắt kết nối khi fd đang mở. Driver giữ dữ liệu tới khi fd cuối đóng và đánh thức bên đang chờ khi offline. Sau khi bị khựng, app đọc lại trạng thái nút hiện tại và chờ nhả phím đang giữ.

## Phần cứng, Device Tree và driver

**Device Tree** mô tả tài nguyên phần cứng cho driver. M1/M4 xác nhận chân nút, nguồn, khổ màn hình và cấu hình SPI. M3 đưa kết quả vào hai overlay độc lập. Driver nút nhận sáu GPIO qua `elt,buttons`. Driver LCD gắn với `elt,st7789`. Chân thực tế, tên thuộc tính và tốc độ SPI chờ xác minh tại G2. Kiểm xung đột GPIO/CS trước khi dùng. [Thông tin phần cứng](../hardware_info.md) · [Overlay](../../kernel/overlays/README.md)

## Build artifact contract

**M3 bàn giao cho M2** Image, DTB/overlay và bộ module cùng phiên bản, kèm manifest nguồn/config/toolchain, hash, kết quả kiểm thử và bản để quay lui. M1/M4 dùng cùng bộ build context gồm config, headers sinh ra và `Module.symvers` khi build module. M2 đối chiếu bộ tệp và USB đích trước khi triển khai trên Pi. [Hồ sơ build](../software_n_tools.md#build-kernel-và-device-tree)

## Ứng dụng và backend

Core dùng chung trạng thái nút, đồng hồ, số liệu hệ thống và kết quả vẽ. Backend Pi gọi hai driver thật. Backend SDL2 mô phỏng nút và màn hình, xóa trạng thái nhấn khi mất focus và ghi rõ số liệu mô phỏng. Hai bản dùng cùng quy tắc đọc lại trạng thái sau khi bị khựng. [Kiến trúc](../architecture.md) · [Kế hoạch kiểm thử](11_TEST_PLAN.md)

**Ai duyệt khi đổi giao ước:** M1+M5 cho nút, M4+M5 cho LCD, M1+M3+M4 cho phần cứng/DT, M2+M3 cho build và deploy. Thay đổi đã duyệt cần kiểm thử cả hai backend khi bị ảnh hưởng.
