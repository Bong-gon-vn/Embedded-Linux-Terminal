# 13 — Quyết định Q01–Q15, TBD và rủi ro

**LOCKED** là lựa chọn đã chốt. **PROPOSED** là phương án dự kiến. **TBD** là dữ liệu hoặc quyết định còn thiếu. **DEFERRED** là hạng mục tạm hoãn khỏi phạm vi hiện tại. **NOT RUN** là chưa kiểm thử. Mỗi dòng có thể có cả phần LOCKED và TBD. [Tiến độ](../progress.md) · [Gate và task](10_TASKS_GATES.md)

| ID | Quyết định hiện hành | TBD, owner và mốc |
|---|---|---|
| Q01 | **LOCKED** Ưu tiên hai custom character drivers dùng GPIO descriptor, GPIO IRQ và SPI Framework. Tái sử dụng controller Linux. Nhóm tự viết UAPI, IRQ/debounce, init ST7789 và truyền frame, đồng thời trace đến controller/thanh ghi/bit. Nếu giảng viên yêu cầu raw MMIO, trình phương án kiến trúc trước khi triển khai. Hướng kết hợp chỉ xem xét nếu giảng viên chấp nhận | **TBD** Giảng viên chấp nhận framework hoặc phương án kết hợp. M1/M4 phối hợp cả nhóm trước phần driver tại G2 |
| Q02 | **LOCKED** USB boot chính, Raspberry Pi Imager, SSH qua LAN hoặc Wi-Fi. Giữ EEPROM hiện trạng nếu USB boot hoạt động | **TBD** Model/revision, RAM, EEPROM version, BOOT_ORDER, USB mass storage support, adapter, model/dung lượng/tình trạng USB, quyền Pi/USB và quyền EEPROM riêng nếu cần. M2 khảo sát T03a, ghi log T03b, bàn giao M3 trước G1 |
| Q03 | **LOCKED** Raspberry Pi OS Lite ARM64 Stable chính thức, giữ cơ chế initramfs mặc định. Giữ image đã khóa trong phát triển | **TBD** Release image, SHA256, stock kernel, phân vùng/mount path thực tế và initramfs tương thích custom kernel. M2/M3 thu ở T04a/T03b, khóa G1 và xác minh custom boot tại G3 |
| Q04 | **LOCKED** Raspberry Pi Linux, `bcm2711_defconfig` làm nền, so stock config rồi điều chỉnh khi cần. GCC `aarch64-linux-gnu-`, cross chính, native Pi dự phòng, WSL2 và Linux native, build scripts chung | **TBD** Commit/config/hash, toolchain, KERNELRELEASE và context tái lập. M3 khóa đầu vào G1, T06 cung cấp output/context trước build module, T07/G3 kiểm trên target |
| Q05 | **LOCKED** Landscape là hướng thiết kế. Backlight luôn bật trong P0 nếu module/mạch cấp nguồn cho phép. PWM ngoài phạm vi bắt buộc. **PROPOSED** 320×240 | **TBD** Datasheet/model, độ phân giải, VCC/mức logic/BL, pinout/CS/DC/RST, RGB/BGR, rotation/offset, init và timing. M1/M4 xác minh trước đấu nối và khóa geometry tại G2, kiểm chứng panel G4 |
| Q06 | **LOCKED** Sáu tactile switch độc lập, active-low nối GND, ưu tiên pull-up nội, 1 = pressed. Dự trù GPIO nút và tín hiệu LCD theo module, VCC/GND, I²C tương lai. LCD chỉ ghi không yêu cầu MISO | **TBD** BCM/header, đặc tính switch/pull-up và GPIO ownership. M1 xác minh wiring, M3 review pinctrl/DT, G2 chốt pinout |
| Q07 | **LOCKED** Hardware SPI. **PROPOSED** SPI0/CE0 nếu phù hợp, bắt đầu từ clock thấp hợp lệ theo datasheet rồi tăng sau khi kiểm chứng. Phương pháp phụ thuộc Q01 | **TBD** Controller/CS/mode, timing, clock tối đa và clock đo được. M3/M4 chốt binding tại G2, đo G4/G5 cùng M1/M2/M5 theo [benchmark](../../tests/benchmark-plan.md) |
| Q08 | **LOCKED** IRQ hai cạnh, delayed work riêng từng nút, cạnh mới restart thời gian chờ, đọc logical GPIO sau debounce, chỉ notify khi stable state đổi. ISR không sleep/busy-wait. 20 ms mặc định ban đầu | **TBD** Giá trị sau tinh chỉnh và bằng chứng bounce/race. M1 đo G4, ghi lý do nếu đổi |
| Q09 | **LOCKED** Hai node và quyền mở độc quyền, Button mask/bit mapping/snapshot/poll generation, LCD RGB565 row-major high byte first synchronous Full Frame, count/errno theo contract. LCD zero-length trả 0, không SPI | **TBD** Geometry chính thức và edge cases lifecycle/concurrency/unbind tại G2. M1/M4/M5 review, G4/G6 kiểm gồm L04 |
| Q10 | **LOCKED** Hai overlay độc lập, named GPIO properties, prefix `elt`, compatible `elt,buttons` và `elt,st7789`. **PROPOSED** `project-buttons-overlay.dts`, `project-lcd-overlay.dts` | **TBD** Tên property cụ thể, phandle, pinctrl, SPI reg/CS/clock, polarity và tên tệp khi review. M3/M1/M4 chốt G2, kiểm resolved tree G4 |
| Q11 | **LOCKED** App C17, graphics tự viết, SDL2 từ package manager cho desktop, Pi backend qua cdev không phụ thuộc SDL2, CMake + Ninja. Windows MSYS2 UCRT64 GCC, Linux native GCC, Pi GCC ARM64 với sysroot phù hợp OS. Kernel theo chuẩn C/Kbuild của kernel | **TBD** GCC, SDL2, CMake, Ninja, MSYS2, sysroot và bản tối thiểu đã test. M5/M3 khóa target ở G1, khóa desktop trước build tương ứng, xác minh test G5 |
| Q12 | **LOCKED** Monotonic keyboard repeat chỉ cho bốn hướng, khởi đầu hold 500 ms/repeat 33 ms. SELECT/RETURN không repeat. Resync + Release Gating khi stall/đổi màn hình, không replay/catch-up. Hardware Test nhấn RETURN để thử và giữ 2 giây để thoát. UI cập nhật độc lập render, dùng frame mới nhất | **TBD** Ngưỡng stall và chỉnh timing nếu cần sau test. M5, review chi tiết backend tại G2 và kiểm G5. **NOT RUN** |
| Q13 | **LOCKED** App non-root, group `elt`, udev `0660`, sudo cho quản trị, systemd auto-start với device dependency và bounded retry, `Restart=on-failure`, delay/rate limit. Manual mode dừng service trước app/CLI | **TBD** Tên user/unit, cách gắn dependency và timeout/retry/rate-limit cụ thể. M2/M5 review interface quyền ở G2, kiểm manual G5 và service G6 |
| Q14 | **PROPOSED** M2 quản lý Pi, deployment và lịch. SSH theo quyền/lịch. Giữ ổn định thiết bị khi người khác test. Owner tự sửa lỗi thành phần | **TBD** Tên M1–M5, lịch, quyền Pi/USB/SSH/EEPROM. Cả nhóm và M2 xác nhận quyền/lịch phù hợp trước từng thao tác, tên và đóng góp trước G7 |
| Q15 | **DEFERRED** Network Boot/NFS. Tài liệu giữ làm tham khảo, không xếp lịch và không tính vào G0–G7 hay P0/P1 | M2/M3 chỉ khảo sát môi trường mạng và NFS nếu có quyết định đưa lại vào scope |

## Risk register

| Risk | Impact | Mitigation / fallback |
|---|---|---|
| Only one shared Pi, other project | high | one owner schedule, separate USB, cross-build, SDL; no shared EEPROM change without consent |
| Unverified USB boot / bad power | high | inspect firmware/adapter at T03a, record stock boot at T03b, recovery media if required |
| Wrong disk flash | high | identify by serial/size/model and owner approval, backup; never arbitrary /dev/sdX |
| LCD voltage/BL/geometry mismatch | high | verify module before wiring, no 5V GPIO, update contract if geometry differs |
| DT conflict (spidev/stock driver) | high | exclusive resource ownership and probe verification |
| Module incompatible with kernel | high | exact tree/config/symvers/arch/version, no force-load |
| IRQ race/bounce/storm or unsafe unload | high | per-key work, locks, cancel/sync, fd lifetime, tests |
| App stalls during full frame | medium | bound updates, monotonic deadlines, latest state resync, no replay; partial update later |
| Driver write succeeds but wrong pixels | medium | visual color/pattern evidence, no false PASS |
| Wrong time after power loss | medium | configure NTP/manual, monotonic durations, no built-in battery RTC |
| App developer overload | medium | P0 graphics primitives only, cut game/polish first |
| Built-in boot fails | high | retain tested .ko release, rollback matching bundle |
| Teacher rejects abstraction level | high | early confirm and revise ADR with group; teach register internals; no silent change |
| Scope creep | high | G5 before extras, day12 freeze |
| NFS loss / network boot disruption | medium | DEFERRED; chỉ xem xét server cách ly khi mở lại phạm vi |

## Known limitations of this handoff

No hardware inspected or powered, no actual Git repository checked/created, no code or build/test executed; all timing/performance examples theoretical. FigJam atlas created on existing board; rendered twice, structural count 123 shapes + 61 connectors. Some long text still visually ellipsized at overview; source text editable, Mermaid/docs retain detail. Các sơ đồ FigJam cũ có thể phản ánh lựa chọn lịch sử. Revision này cập nhật Mermaid trong workspace. Main diagram uses cross-reference labels to avoid connector crossings, not all relationships drawn as direct wires. Detailed diagrams in Mermaid are conceptual and not a substitute for validated schematics/actual source trace. API specifics depend on selected kernel; external reference links may evolve. UAPI đã khóa theo Q09. Phản hồi giảng viên, chi tiết G2 và bằng chứng test còn chờ.
