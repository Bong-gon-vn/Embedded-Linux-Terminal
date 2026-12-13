# 08 — Interface Contract v1

Q09 khóa UAPI Button/LCD và các errno dưới đây. Q10 khóa hai overlay và compatible. Q13 khóa quyền truy cập và nguyên tắc readiness. **G2 còn chờ** geometry thật, pinout/bindings, chi tiết concurrency/lifecycle/unbind và review owner. T03b stock boot trước G1/G2 sau khi xác nhận Pi/USB. M1+M5 review Button, M4+M5 LCD, M1+M3+M4 Hardware/DT, M2+M3 deployment/build. Thay đổi interface đã khóa cần phê duyệt và test cả hai backend.

## UAPI-BUTTON v1 — LOCKED

Device `/dev/project_buttons`. Read-only, một phiên mở đọc độc lập, fd mở với O_RDONLY | O_CLOEXEC. `open`: nhận trạng thái ban đầu kể cả nút đang giữ, per-open generation chưa đọc; không phát action ngay cho held-at-open. `read`: count đúng 1 byte (count 0 trả 0 theo quy ước POSIX; kích thước ngoài 0 và 1 trả -EINVAL); trả 1 và snapshot ổn định bất kể có thay đổi mới; không chờ IRQ. Không sử dụng file offset/EOF semantics, nonseekable. `poll`: đăng ký wait queue, POLLIN | POLLRDNORM nếu initial unread hoặc generation thay đổi so với lần read thành công; HUP/ERR nếu offline. Không báo readable liên tục chỉ vì `read` có thể snapshot. `close`: giải phóng per-open context. O_NONBLOCK không thay đổi snapshot semantics. Phiên mở đọc độc lập xung đột trả -EBUSY. Layout UAPI là một byte bitmask, độc lập với C bit-field và union. Không ioctl/write ở v1.

| Bit | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|---|---|---|---|---|---|---|---|---|
| Ý nghĩa | Reserved | Reserved | RETURN | SELECT | RIGHT | LEFT | DOWN | UP |
| Giá trị | 0 | 0 | 0/1 | 0/1 | 0/1 | 0/1 | 0/1 | 0/1 |

1 pressed (logical), 0 released. Bit mapping independent of actual BCM pins and ARM ABI. Ví dụ 0x00 none, 0x01 UP, 0x11 UP+SELECT, 0x3F all. Không serialize struct native, không pointer/long trong wire format. Timestamps, generation, debounce internal, không truyền lên user ở v1. Không đảm bảo nhận toàn bộ edge lịch sử; notification gộp; state snapshot không phải queue. Bảo đảm snapshot nhất quán và không mất notification sau khi read thành công (ack đúng generation đã copy); lỗi copy không ack. Thứ tự lock/copy/reschedule xem 05. App loop kiểm tra lỗi poll, EINTR và timeout, dùng monotonic; sau stall resync, không replay. UAPI không xử lý hold/repeat/double click. Nếu app cần exact event history tương lai thì version mới, không giả vờ C là FIFO.

## UAPI-LCD v1 — LOCKED semantics, geometry TBD

Device `/dev/project_lcd`, O_WRONLY | O_CLOEXEC; Single Writer, open khác -EBUSY. 320×240 landscape **conditional on verified hardware**; 76,800 pixels; RGB565 2 bytes/pixel; exact 153,600 bytes. Pixel coordinate top-left (0,0), x increases right, y increases down, index=(y*width+x)*2. Wire bytes high first, low second, independent of CPU endian. Numeric color red F800→F8 00, green 07E0→07 E0, blue 001F→00 1F, black 0000, white FFFF. RGB vs BGR hardware mapping handled driver/rotation, logical contract RGB. No header, no padding, no compression, no partial-frame accumulation. `write`: count 0 → 0, không gửi command hay pixel data qua SPI (đã chốt). Kích thước dương sai → -EINVAL. Validate before transfer; whole buffer copy, synchronous SPI, return exact count or negative errno. Không trả thành công một phần frame. Nếu app quan sát short count, coi đó là lỗi, chỉ gửi lại toàn frame sau khi phục hồi. Do not use typical write-all loop sending remainder for this protocol. Driver errors may leave display partly updated; no atomic/visual ACK promise. No read/seek/mmap/ioctl MVP; no automatic partial update from short write. `close`: release per-open ref. `present` backend converts canonical numeric pixels to wire; desktop uses native texture conversion. Kernel validates actual bus max transfer/message and chunks internally; app doesn't know chunk boundaries.

## Errno LOCKED và chi tiết lifecycle TBD

| Condition | Kernel errno (âm) hoặc lỗi do OS | App behavior |
|---|---|---|
| Device absent | open fails ENOENT/ENODEV | log; bounded retry or stop |
| Device offline/unbind | ENODEV; poll ERR/HUP; wake sleepers | close fd; recover/restart bounded |
| Bad request size or invalid parameter | EINVAL | treat as interface bug |
| Invalid user buffer | EFAULT | no ack / no SPI transfer if copy fails |
| Concurrent open rejected | EBUSY | stop service before manual run; no competing test |
| Interrupted wait | userspace EINTR as applicable | recompute deadline; retry if not stopping |
| SPI failure | propagate appropriate negative errno | stop/resync; retry full frame if safe |
| Permissions | EACCES/EPERM from OS | fix udev/service group, not chmod 666 |

Use kernel negative errno, user sees syscall -1 and errno. Các tình huống lifecycle/concurrency/unbind chưa xác định review tại G2. Giữ no-seek, cleanup và bảo vệ fd còn mở khi unbind. `read/poll` race contract must be tested (change after snapshot during copy, simultaneous changes, poll registration race). Keep context valid until open fd released; removal test after safe lifetime design. Service readiness must correspond to successfully initialized drivers. No concurrent CLI test while app holds exclusive device; stop service first. Device nodes dynamically assigned major/minor, stable names; udev permissions and group in deployment docs; no assumption of fixed major.

## Hardware and DT contract

Owner M1 supplies validated pin map and electrical info. M4 supplies SPI mode/CS/max frequency, RST/DC/BL polarity, reset sequence and actual geometry. M3 writes/reviews overlay (hai overlay độc lập, Button `elt,buttons` và LCD `elt,st7789`). Button dùng sáu named GPIO properties. Tên property, phandle, pinctrl, polarity, SPI child reg và frequency còn TBD G2. M1/M4 driver property names exactly match overlay. Confirm no conflicts with spidev, existing GPIO keys, other Pi user. Pin changes update hardware.md + overlay; logical key bits remain invariant. Do not use Pi pinout from old example GPIO0. TBD giữ đến khi có bằng chứng thực tế. Các tên file và vị trí được mô tả trong [kernel/overlays](../../kernel/overlays/README.md).

## Build artifact contract

Manifest fields: release ID, target board/arch, source commit, config hash, toolchain exact version/prefix, kernel release, boot image name/hash, board DTB and overlays/hashes, module directory, module vermagic/hash, build context path or reproduction recipe, app binary hash/arch/dependencies, source PR/commit, boot config changes, rollback release, owner/date and test evidence. M3 provides generated headers, Module.symvers, exact .config and kernel release; external modules built against matching output. M2 verifies before deploy. Stage directories on host and verify USB identity; never install into host `/lib/modules` by mistake. Source code in Git, large artifacts stored separately with manifest. Never include SSH private keys/passwords.

## Common backend parity

Common C API (proposed names in 07); core sees stable state, time, metrics validity, present success/error. SDL2 backend maps press/release/focus loss to state, no hardware debounce exact timing, no kernel IRQ. Pi backend poll+read latest state; app non-root, group `elt`, udev `0660`; serializes wire frame; system monitor obtains OS APIs; SDL mock metrics labeled. Both honor input resync and no repeat backlog. Common tests on desktop + Pi. API name changes permitted before sign-off, not after without PR.
