# MASTER HANDOFF — Embedded Linux Multi-function Terminal / Phase 0 v1.0

Bản gộp 18 tài liệu tự soạn, cập nhật theo revision quyết định Q01–Q15 sau phê duyệt G0. Các liên kết trỏ đến tài liệu và sơ đồ trong repository. Đây là thiết kế và kế hoạch. Kết quả kiểm chứng thực tế theo dõi ở [tiến độ](progress.md), yêu cầu giảng viên nằm trong [PDF đề bài](references/Final%20Project%20Description%20HK1-26-27.pdf).

---

<!-- Source: README.md -->

# Embedded Linux Multi-function Terminal — Phase 0 handoff v1.0

Ngày baseline: 2026-12-12. Ngôn ngữ tài liệu: tiếng Việt, thuật ngữ kỹ thuật tiếng Anh. **G0 đã duyệt phạm vi và kiến trúc cấp cao. Bản trong workspace là revision hiện hành Q01–Q15. Gói ZIP lưu snapshot gốc.** Khảo sát và stock USB boot trên USB riêng đã xác nhận quyền đi trước G1/G2. Lượt cập nhật này chỉ sửa tài liệu. Stock boot, flash, build, deploy và test Pi chưa thực hiện. [Tiến độ](progress.md) · [Gate và task](phase0/10_TASKS_GATES.md)

## Bắt đầu ở đây

- [AI_HANDOFF.md](AI_HANDOFF.md): prompt tự chứa để đưa vào Work/Codex/AI khác; bắt đầu bằng kiểm tra môi trường và kế hoạch, không tự ý viết code trước gate.
- [00_BASELINE.md](phase0/00_BASELINE.md): quyết định chính thức, phạm vi, mục tiêu, các lựa chọn bị loại và lý do.
- [01_ARCHITECTURE.md](phase0/01_ARCHITECTURE.md): kiến trúc tổng thể và đồ thị phụ thuộc, đầu vào/đầu ra từng khối.
- [02_HARDWARE.md](phase0/02_HARDWARE.md): phần cứng, pinout dự kiến, nguồn và kiểm tra.
- [03_BOOT_DEPLOYMENT.md](phase0/03_BOOT_DEPLOYMENT.md): boot, USB, rootfs, Network Boot/NFS tham khảo (DEFERRED), systemd, rollback.
- [04_KERNEL_BUILD.md](phase0/04_KERNEL_BUILD.md): kernel ARM64, cross-compile, DT, Kconfig/Kbuild, module/built-in.
- [05_BUTTON_DRIVER.md](phase0/05_BUTTON_DRIVER.md): IRQ/debounce/state/notify, đồng bộ, lỗi, vòng đời.
- [06_LCD_DRIVER.md](phase0/06_LCD_DRIVER.md): SPI framework, init, frame, transfer, cleanup.
- [07_APPLICATION.md](phase0/07_APPLICATION.md): app C, SDL2/Pi backend, event loop, UI, graphics, timer, test.
- [08_INTERFACE_CONTRACTS.md](phase0/08_INTERFACE_CONTRACTS.md): UAPI LOCKED, chi tiết chưa xác minh và review owner ở G2.
- [09_TEAM_REPO_TOOLS.md](phase0/09_TEAM_REPO_TOOLS.md): 5 vai trò, tree, Git, tool matrix, môi trường.
- [10_TASKS_GATES.md](phase0/10_TASKS_GATES.md): thứ tự thực hiện, phụ thuộc, gate, lịch 14 ngày, deliverables.
- [11_TEST_PLAN.md](phase0/11_TEST_PLAN.md): test case độc lập và tích hợp, tiêu chí, biểu mẫu evidence (chưa chạy).
- [12_VIVA_REPORT.md](phase0/12_VIVA_REPORT.md): học từ API xuống bit, truy vết source, báo cáo và demo.
- [13_TBD_RISKS.md](phase0/13_TBD_RISKS.md): danh sách chưa chốt, người chịu trách nhiệm, phương án dự phòng.
- [14_REFERENCES.md](phase0/14_REFERENCES.md): yêu cầu môn học, bài giảng, tài liệu chính thức.
- [15_DIAGRAMS.md](phase0/15_DIAGRAMS.md): toàn bộ sơ đồ Mermaid nhúng Markdown. Các tệp `.mmd` tương ứng nằm trong `diagrams/`, dễ paste vào Mermaid Live Editor, VS Code, Obsidian hoặc AI.

## FigJam

Board chính thức: https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled

Architecture atlas: https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled?node-id=87-1449 (section 87:1449). 123 shape + 61 connector; 7 panel. Sơ đồ cũ được giữ nguyên và có thể chứa lựa chọn lịch sử; khi xung đột sử dụng baseline v1.0 này. Không coi sơ đồ cũ kernel7l.img là target đã chốt. Sơ đồ boot cũ: node 65:614; cây repo: node 70:969. Quy định: [FIGMA_GUIDELINES.md](references/FIGMA_GUIDELINES.md).

Xem [bảng quyết định Q01–Q15](phase0/13_TBD_RISKS.md), [checklist khảo sát](hardware-survey.md) và [kế hoạch benchmark](../tests/benchmark-plan.md).

## Quy ước trạng thái

- **LOCKED**: người dùng đã quyết định; không tự ý đổi.
- **PROPOSED**: thiết kế kỹ thuật đề xuất, có thể duyệt/hiệu chỉnh trước triển khai; không biến thành yêu cầu đã xác nhận.
- **TBD**: phải xác minh bằng tài liệu chính thức/thiết bị thật hoặc chủ sở hữu.
- **OPTIONAL**: chỉ triển khai sau P0, không được làm chậm demo.
- **DEFERRED**: tạm hoãn khỏi phạm vi hiện tại. Q15 không lên lịch.
- **NOT RUN**: test chưa thực hiện. Không có PASS giả.

Thứ tự ưu tiên khi xung đột: yêu cầu chính thức của giảng viên → quyết định người dùng đã chốt → hợp đồng được cả nhóm duyệt → thiết kế đề xuất → ví dụ/bài giảng cũ. Nếu mâu thuẫn giữa yêu cầu thầy và baseline, dừng ở gate để thống nhất. Không làm thay đổi dự án IoT của bạn có Pi dùng chung. Không đưa các tài liệu dự án khác vào gói này.

---

<!-- Source: AI_HANDOFF.md -->

# Prompt handoff cho AI/Work/Codex — Phase 0 baseline

Bạn là kỹ sư Embedded Linux hỗ trợ nhóm 5 SV xây dựng Embedded Linux Multi-function Terminal, Pi4 ARM64. Đọc toàn bộ README.md, docs/00–15, diagrams/ và references/ (đặc biệt PDF yêu cầu môn học và 2.1–2.5). Không sử dụng nội dung dự án khác. Gói này là thiết kế, không phải repo mã nguồn đã triển khai. Không giả định có Pi, SSH, quyền Git hay file khác ngoài những gì kiểm tra được.

## Phạm vi bất biến

Xem [Q01–Q15](phase0/13_TBD_RISKS.md) để phân biệt quyết định với dữ liệu TBD. Baseline LOCKED dùng Pi 4 ARM64, Raspberry Pi OS Lite Stable với initramfs mặc định và USB boot, Raspberry Pi Linux với bcm2711_defconfig/GCC ARM64, hai custom character devices, GPIO/IRQ/SPI framework, hai overlay, UAPI Button/LCD v1, C17/SDL2/CMake + Ninja, module trước built-in và systemd/manual. Q01 chờ giảng viên, Q14 PROPOSED, Q15 DEFERRED.

## Việc đầu tiên (không viết code ở lượt handoff này)

1. Tóm tắt baseline và đọc đúng source. Kiểm tra trạng thái thực tế của repo/host nếu có tool và quyền, không nói đã kiểm tra khi chưa. Liệt kê khác biệt giữa tài liệu và trạng thái thật. Không tự tạo repository, commit/push, sửa FigJam, flash hoặc deploy nếu user chưa yêu cầu.
2. G0 đã duyệt phạm vi và kiến trúc. Sau khảo sát T01/T03a/T04a, stock USB boot T03b được phép trước G1/G2 khi quyền dùng Pi và USB riêng đã xác nhận. Thao tác thiết bị phải nằm trong scope lượt được giao. Dùng khảo sát và bằng chứng stock boot để T04b khóa môi trường ở G1. [Gate và task](phase0/10_TASKS_GATES.md)
3. Theo dõi owner và mốc cần dữ liệu của [Q01–Q15](phase0/13_TBD_RISKS.md). Giữ giá trị chưa xác minh ở trạng thái TBD. UAPI Q09 đã khóa. G2 chốt pinout, geometry, DT details và edge cases lifecycle/concurrency/unbind cùng các owner. Quy tắc LCD đã chốt là `write(count = 0)` trả 0 và không truyền SPI, xem [L04](phase0/11_TEST_PLAN.md#l04). Các phần độc lập theo scope và phụ thuộc riêng. Dừng khi gate cần user xác nhận.
4. Khi được phép triển khai, lập kế hoạch theo task với output, lệnh dự kiến, test, rollback và owner. Ưu tiên P0. Mỗi task nhỏ dùng PR/commit khi được phép, ghi evidence thực tế và giải thích source trace cho vấn đáp. Khi chỉ có host, đánh dấu test phần cứng NOT RUN.

## Quy tắc kỹ thuật bắt buộc

- Kernel + driver là C/Kbuild, không CMake cho module. App C thuần với CMake. Không trộn x86 headers/libs vào ARM64. Dùng exact kernel commit/config/toolchain/build tree/generated headers/Module.symvers; không force load incompatible module. Kernel release/manifest cập nhật đồng bộ. Không lấy ARM32 zImage/kernel7l từ video làm target ARM64. Không dùng U-Boot nếu chưa duyệt.
- GPIO descriptor API + DT; không hardcode chân, không direct MMIO cạnh tranh controller. IRQ minimal, debounce deferred work, no sleep/busy-wait in hard IRQ; stable u8, wait queue + per-open change tracking, no historical queue. Race-free state/generation, user copy ngoài spinlock, acknowledge đúng snapshot; cleanup IRQ/work/open fd lifetime. App interprets hold/repeat, resync after stall, no replay.
- ST7789 spi_driver + DT, exclusive CS, validate init from real module; framebuffer đúng full-frame size theo geometry đã xác minh ở G2, high-byte-first RGB565, row-major, sync write, validate and copy whole buffer, chunk using controller/panel limits, serialize, no fake visual success. No graphics in kernel. Do not assume BL safe, 5V GPIO forbidden. Actual geometry/pinout TBD before wiring/ABI freeze.
- App dùng keyboard repeat chỉ bốn hướng, hold 500 ms và repeat 33 ms ban đầu. Resync/release gating sau stall hoặc đổi màn hình. Hardware Test giữ RETURN 2 giây để thoát. SDL backend simulates contract only; no claim physical verification. Core C uses portable types fixed width; platform-specific metrics/time/input/render in backend. Pi app /dev files, not raw GPIO/SPI. Monotonic timer, no busy polling, process timers even under input. No audio requirement. Clean error and graceful stop.
- systemd auto-start chạy một instance non-root, group elt, udev 0660, dependency + bounded retry và Restart=on-failure có delay/rate limit. Dừng service trước chạy tay. Backup bộ boot/DT/module tương ứng. Chỉ flash USB hoặc đổi EEPROM trong phạm vi được phép, giữ EEPROM nếu USB hoạt động. Q15 DEFERRED.
- Use source citations from docs/14 and pinned code/datasheet; explain actual source, not generic invented register path. Record real test evidence. Report 25–30p per teacher and contribution page.

## Response format for each approved phase

State current gate and actual facts; task IDs, changes and files; exact commands run and results (or planned/not run); test matrix with PASS/FAIL/BLOCKED/NOT RUN; remaining issues and owner; risks, rollback, deviations/proposed decisions. No background promise. Do not declare full completion until evidence exists. End by stating next gate/action, not writing beyond scope. Update interface docs and diagrams when contract changes are approved.

**First request to AI:** “Đọc bộ handoff này, rà soát Phase 0, lập kế hoạch chi tiết và flowchart trước khi code. Không tự thay đổi baseline hoặc chạy lệnh có thể ảnh hưởng Pi/USB/repository. Chỉ đề xuất và xác minh các thông số còn thiếu; dừng ở gate cần duyệt.”

---

<!-- Source: docs/00_BASELINE.md -->

# 00 — Baseline, phạm vi, ADR

## Yêu cầu môn học

Nguồn chính thức: [Final Project Description HK1-26-27.pdf](references/Final%20Project%20Description%20HK1-26-27.pdf), mục Đánh giá cuối kỳ, lựa chọn 2 (phát triển hệ thống nhúng Linux). Nhóm tối đa 5 SV. Viết driver LCD hoặc LED 7 đoạn, kết hợp button. Driver dạng module và cài đặt là mức độ đáp ứng; biên dịch chung với kernel là mức độ tốt. Viết chương trình test và ứng dụng driver để giao tiếp input/output; tự chọn nội dung demo. Raspberry Pi hoặc kit tương tự. Demo phần cứng, trình bày và vấn đáp, báo cáo 25–30 trang; tiếng Anh với lớp tiếng Anh; trang ngay sau bìa phải ghi rõ đóng góp từng thành viên. Lab C404B tuần 8 và 9 (Thứ 3 cả ngày) cho nhóm mượn kit, tự trang bị lưu trữ và ngoại vi; đối chiếu lịch thật với giảng viên. Không nhầm yêu cầu PCB bắt buộc của lựa chọn AVR với lựa chọn Linux. **Hai tuần là thời hạn kế hoạch nhóm đã nêu, không phải lịch tuyệt đối xác nhận trong PDF.**

## Phê duyệt và phụ thuộc Phase 0

**G0 đã duyệt** phạm vi và kiến trúc cấp cao. Sau khảo sát và xác nhận quyền dùng Pi/USB riêng, stock USB boot cung cấp dữ liệu cho G1 khóa phiên bản và môi trường. G2 tiếp theo dành cho các Interface Contract. Công việc độc lập theo phạm vi và phụ thuộc tương ứng. Quy tắc LCD `write(count = 0)` đã chốt trả 0 và không truyền SPI. Các semantics Q09 được khóa, còn chi tiết triển khai chưa xác định review tại G2. Xem [quyết định Q01–Q15](phase0/13_TBD_RISKS.md) để phân biệt LOCKED, PROPOSED, TBD, DEFERRED và NOT RUN. [Gate](phase0/10_TASKS_GATES.md) · [Contract](phase0/08_INTERFACE_CONTRACTS.md)

## Bảng quyết định

| ID | Trạng thái | Quyết định | Lý do / hệ quả |
|---|---|---|---|
| ADR-01 | LOCKED | Embedded Linux Multi-function Terminal, Pi 4 Model B | Đúng đề LCD + button, sản phẩm có nhiều app |
| ADR-02 | LOCKED | ARM64, Raspberry Pi OS Lite ARM64 Stable chính thức, initramfs mặc định | Hỗ trợ kernel, ecosystem và thư viện, không cần desktop |
| ADR-03 | LOCKED | USB boot chính, Network Boot/NFS DEFERRED, không U-Boot | Một Pi dùng chung, USB 64GB riêng, demo độc lập |
| ADR-04 | LOCKED | Phương án B, 5 thành viên | Cân bằng tương đối, phát triển song song |
| ADR-05 | LOCKED | ST7789 2.8 inch, hardware SPI + Linux SPI framework | Không viết lại controller; hiểu đường xuống thanh ghi |
| ADR-06 | LOCKED | 6 nút UP DOWN LEFT RIGHT SELECT RETURN, GPIO descriptor API | Không hardcode GPIO trong logic; map qua DT |
| ADR-07 | LOCKED | Interrupt cả nhấn/thả; State + Notification | Không replay backlog; driver giữ state, app tự hiểu thao tác |
| ADR-08 | LOCKED | Custom character device cho cả hai driver | Đúng mục tiêu học cdev, system call, user/kernel |
| ADR-09 | LOCKED | Full frame trước, partial update sau | Contract đơn giản, dễ mock; tối ưu sau |
| ADR-10 | LOCKED | App C17, graphics nhỏ tự viết, CMake + Ninja | Kiểm soát pipeline pixel; cùng source desktop/Pi |
| ADR-11 | LOCKED | SDL2 desktop + backend Pi thật | App phát triển không cần Pi; không phải giả lập kernel |
| ADR-12 | LOCKED | Landscape, dự kiến 320×240 | Dashboard dễ bố trí; kiểm tra LCD thật trước cố định ABI |
| ADR-13 | LOCKED | Menu, System Monitor, Clock & Timer, Hardware Test | P0 đủ demo input/output; không bắt buộc game |
| ADR-14 | LOCKED | Hai Device Tree Overlay độc lập | Tách hardware mapping khỏi logic driver |
| ADR-15 | LOCKED | Cross compilation chính, native khi cần | Không tranh Pi khi build; host x86_64 → target arm64 |
| ADR-16 | LOCKED | Build scripts + khóa phiên bản, feature branch + PR | Reproducibility, traceability, không commit artifacts |
| ADR-17 | LOCKED | systemd auto-start + manual launch | Thiết bị độc lập, có chế độ debug |
| ADR-18 | LOCKED | Module trước, built-in sau | Nghiệm thu từng bước và đạt mục tiêu nâng cao môn học |
| ADR-19 | LOCKED | Cảm biến sau, không âm thanh trong MVP | Không tăng rủi ro. Motor cũng ngoài phạm vi |
| ADR-20 | LOCKED | App C17, nút pull-up active-low, per-button delayed work 20 ms mặc định, Single Reader/Writer | Phần pinout, môi trường và timing sau tinh chỉnh vẫn TBD |

## ARM32 vs ARM64 (lý do bảo vệ)

Cortex-A72 của Pi 4 hỗ trợ AArch32/AArch64. Cùng SoC, GPIO/SPI, điện áp và mạch. ARM32 dùng con trỏ/long 32bit Linux ABI thông thường; ARM64 64bit, int vẫn 32bit; nhiều thanh ghi, phép toán 64bit thuận lợi, có thể tốn RAM hơn. ARM64 không làm SPI nhanh gấp đôi, không thêm GPIO, không tự làm driver module hóa hơn. 320×240×2 byte giống nhau ở cả hai. Tính module hóa đến từ tách DT, subsystem, driver, UAPI và backend.

Ba lý do mạnh: (1) tài liệu kernel Raspberry Pi nói từ 6.18 không hỗ trợ build kernel 32bit BCM2711; ARM64 thuận lợi nâng cấp và bảo trì. Điều này không đồng nghĩa upstream ARM32 hay user space armhf biến mất. (2) PyTorch phân phối Linux aarch64/x86_64; TensorFlow có gói Linux ARM64 CPU do AWS duy trì; ARM32 thường cần bản cũ/build riêng. (3) Node.js xếp Linux arm64 Tier 1, ARMv7 Experimental từ v24; Rust aarch64 GNU Linux Tier 1, ARMv7 hardfloat Tier 2. Đây là ví dụ cụ thể, không khẳng định mọi cộng đồng bỏ ARM32. Pi 4 chưa chắc đủ RAM/CPU cho AI lớn; AI không nằm trong MVP. Nguồn: [14_REFERENCES.md](phase0/14_REFERENCES.md).

Nếu đổi architecture: hardware giữ nguyên; boot/rootfs đổi bộ image, ABI; kernel đổi ARCH/toolchain/config/output; module build lại đúng kernel; app rebuild với target libs; desktop không đổi nếu portable. Kernel 64bit có thể chạy user space 32bit nếu có compat + libs; kernel module không dùng chéo. Không dùng mixed ABI cho baseline.

## Phạm vi

P0 bắt buộc: USB boot, self-built kernel ARM64, 2 .ko driver, test độc lập, C app + desktop/Pi backend, menu/monitor/clock/stopwatch/countdown/hardware test, report. P1: built-in hai driver, auto-start systemd (đích đã chốt, ưu tiên sau core), polish, phục hồi ổn định. P2: partial update, Pomodoro, game nếu đủ thời gian. Network Boot/NFS là DEFERRED, ngoài mọi gate và P0/P1. Future: sensor AHT20/BMP280, INMP441, audio, AI. Các thiết bị có sẵn khác không phải yêu cầu tích hợp.

**Gate cho phần driver:** xác nhận với giảng viên về framework GPIO/SPI trước khi duyệt contract driver liên quan và viết driver. Đề viết driver, không chỉ bật overlay stock để dùng driver LCD có sẵn. Hai driver custom phải thực hiện logic thật; dùng framework để điều khiển controller. Không dùng `/dev/spidev` + userspace GPIO làm sản phẩm thay driver kernel. Phản hồi của giảng viên vẫn TBD. Nếu yêu cầu raw MMIO, đánh giá và trình thay đổi ADR trước khi triển khai. Chỉ xem xét phương án kết hợp nếu giảng viên chấp nhận.

---

<!-- Source: docs/01_ARCHITECTURE.md -->

# 01 — Kiến trúc và đồ thị phụ thuộc

Xem sơ đồ [Mermaid](phase0/15_DIAGRAMS.md), bản `.mmd` trong [diagrams](diagrams/). Năm tầng là cách chia trách nhiệm học tập, không phải mô hình OSI hay năm tiến trình chạy nối tiếp. T4 nằm **bên trong kernel space của T3**. T2 là luồng boot/deploy, không tham gia syscall nút/LCD khi đã chạy. Hardware, boot, kernel, driver, app liên kết chéo. Host laptop là môi trường ngoài Pi, không phải tầng 6. Rootfs có user-space programs, thư viện, config và module files; /proc /sys /dev là filesystem/giao diện được mount hoặc tạo khi chạy. `/root` chỉ là home của root, không phải root filesystem `/`.

## Ba bình diện

| Bình diện | Thành phần | Dữ liệu đi qua | Kết thúc |
|---|---|---|---|
| Startup | Power/ROM/EEPROM/firmware → kernel/DT → rootfs → PID1 → driver readiness → service | boot images, config, DTB, kernel cmdline, root= | App process |
| Runtime | Buttons → SoC → IRQ/GPIO → custom driver → syscall → App → graphics → LCD driver → SPI → LCD | điện áp, IRQ, u8 state, frame bytes, SPI symbols | ánh sáng pixel / hành động app |
| Development | repo/source/config/toolchain → native/cross build → deploy → test → PR | source/patch, Image/DTB/.ko, app executable, manifest, logs | release + rollback |

## Sơ đồ thành phần theo IO

| ID/khối | Tầng | Input | Xử lý/trách nhiệm | Output | Kết nối/owner |
|---|---|---|---|---|---|
| H1 Pi power | 1 | nguồn 5V đúng chuẩn | cung cấp rail, GND | nguồn Pi/ngoại vi phù hợp | M1 |
| H2 switches | 1 | lực nhấn/thả | đóng/mở với pull-up | logical active-low đã khóa, GPIO cụ thể TBD | H3/M1 |
| H3 GPIO controller | 1 | pin signal, control registers | input read, pinmux/pull, edge detect | GPLEV, IRQ event | K3/M1 |
| H4 Cortex-A72/IRQ | 1 | machine code, IRQ controller | exception, execute code | xử lý kernel | K3 |
| H5 SPI controller | 1 | MMIO settings, FIFO/DMA | shift bits, clock, CS | MOSI/SCLK/CS | LCD |
| H6 TFT | 1 | SPI commands/data, DC/RST, power | ST7789 internal GRAM, scanning | pixel colors | M4 |
| H7 storage/network | 1 | USB/Ethernet | sector/network I/O | boot/root data | B/K |
| B1 Boot ROM | 2 (physical H) | power/reset | đọc EEPROM bootloader | bootloader starts | B2 |
| B2 EEPROM | 2 | BOOT_ORDER | tìm boot media USB/LAN | firmware load | B3/M2 |
| B3 boot partition | 2 | firmware/config/image/DT | load image, resolve overlays | kernel entry + DTB + cmdline | K1 |
| B4 rootfs | 2/3 | kernel root= and storage driver | mount ext4/NFS | `/` + /lib/modules, usr libs | PID1 |
| B5 systemd/udev | 2/user space | init and device events | mount, service, permissions | app process and /dev ready | M2 |
| K1 build artifacts | 3 | source, .config, compiler | Kbuild | Image, modules, DTBs, headers, symvers | M3→M2/M1/M4 |
| K2 OF/DT | 3 | resolved tree | platform/SPI matching, properties | descriptors, devices, IRQ resources | D1,D2 |
| K3 GPIO/IRQ core | 3 | descriptors and interrupt requests | GPIO/pinctrl/irqchip → register access; dispatch | logical pin values/IRQ callbacks | D1/H3 |
| K4 SPI core/controller | 3 | spi_device/messages/transfers | scheduling, controller-specific transfer | wire data, status | D2/H5 |
| K5 VFS/cdev | 3 | fd, syscall | file_operations dispatch, user copy | return byte count/error/readiness | D1,D2,A4 |
| K6 proc/sys/clock/fs APIs | 3 | scheduler/memory/thermal data | report metrics and time | user-facing values | A2 |
| D1 Button driver | 4 | descriptors + edges, open/read/poll | debounce, stable u8, generation, wait queue | snapshot and readiness | M1→A4 |
| D2 ST7789 driver | 4 | spi_device/DT, write 153600 B provisional | reset/init/window/chunk/transfer | SPI commands/data, write status | M4→A4 |
| A1 input policy | 5 | state snapshots + monotonic time | press/hold/repeat/resync | actions | A2 |
| A2 app modules | 5 | actions, metrics/time | state machine, menu/timer/test | draw commands/state | A3 |
| A3 graphics | 5 | draw commands, fonts | clip and rasterize | canonical RGB565 buffer | A4 or A5 |
| A4 Pi backend | 5 | wait/present/time/metrics calls | fd, poll/read, serialize bytes, write, system APIs | state/metrics/status and output frame | K5/K6 |
| A5 SDL2 backend | 5 | keyboard/window events | translate to six-button state; SDL texture/render | desktop visual output, simulated state | Host |
| Dev | outside | repo, target contract | host build/tests, scripts, PR | artifacts, release manifest | M2 |

Stock USB boot T03b trong luồng development xác minh nền tảng OS trước G1/G2, sau xác nhận Pi và USB riêng. Startup ở bảng trên mô tả hệ thống hoàn chỉnh. Các bước probe custom driver và chạy app thuộc các mốc tích hợp sau. [Gate và phụ thuộc](phase0/10_TASKS_GATES.md)

Q09 khóa UAPI. Q10 khóa hai overlay `elt,buttons` và `elt,st7789`. G2 chốt pinout, framebuffer geometry và binding chi tiết. App non-root qua group `elt` với udev `0660`. [Contract](phase0/08_INTERFACE_CONTRACTS.md)

## Cross-layer contracts

- Hardware→DT/drivers: BCM and header pin map, voltage, polarity, pinmux, SPI bus/CS/mode/speed, reset/DC/BL, datasheet. Must freeze after validation.
- Boot↔kernel: kernel image, matching DTB/DTBO, module tree release, boot config/cmdline and rootfs. Boot loads kernel; kernel mounts rootfs (possibly initramfs intermediary). Firmware files remain vendor-provided.
- Kernel→drivers: exact commit/config/architecture/compiler/build tree/generated headers/Module.symvers/release. External .ko uses target kernel tree not host kernel headers.
- DT→drivers: matching compatible string and descriptor names, SPI child reg CS and pinctrl. Exclusive ownership; disable conflicting spidev/stock driver at chosen chip select. Never bind duplicate driver.
- Drivers→app: versioned UAPI (read/poll/write, bitmask, frame order, error semantics), device readiness/permissions. App never reads raw MMIO.
- Kernel→app: syscalls, VFS, /proc and /sys, time. System monitor bypasses custom button/LCD for metrics but still uses LCD driver for presentation.
- App→deployment: ARM64 executable, target runtime dependencies, service working dir/args, graceful stop, retry/error policy. Desktop binary not deployable on Pi.
- User→app: physical button actions; app→user pixel output closes interaction loop. SDL backend simulates same contract, not hardware timing/IRQ or kernel ABI.

## Independence and substitution

Hardware can be wired after pin validation, driver source developed against exact tree without Pi, app uses SDL/mock, boot owner prepares stock OS before drivers, kernel owner builds baseline before source drivers ready. Test hardware requires Pi. Change debounce inside D1 does not change app interface; change SPI chunking inside D2 does not change full-frame contract. Changing pin mapping changes hardware + DT, not app; changing resolution/pixel format may affect app graphics, UAPI, driver, test frames; change must coordinate. Change kernel requires rebuild all custom modules; change rootfs/ABI may need app rebuild; USB→network boot changes deployment/root mount, not application semantics. No architecture swap solely for optimization without ADR.

## Diagrams vs reality

FigJam section visual nesting, Mermaid sources are editable descriptions. Cross reference IO1: VFS/user-driver interface; DT1: boot DTB→kernel resolved tree; SYS1: metrics→app. The old boot diagram shows `kernel7l.img`, historical ARM32 teaching example; new ARM64 image `kernel8.img` or explicitly configured custom name. Device tree base from Pi firmware/kernel; overlay self-authored and compiled, applied by firmware. No implication that all driver code resides on FAT partition or systemd runs inside kernel. The diagram itself is not code or a validated wiring plan.

---

<!-- Source: docs/02_HARDWARE.md -->

# 02 — Hardware (M1 chủ trì; M4 phối hợp)

Xem [checklist khảo sát phần cứng](hardware-survey.md) để ghi dữ liệu thực tế. P0 giữ backlight luôn bật nếu module và nguồn cho phép, PWM ngoài phạm vi bắt buộc. Sáu tactile switch độc lập active-low nối GND, ưu tiên pull-up nội. CS/DC/RST/BL phụ thuộc module. MISO không bắt buộc cho LCD chỉ ghi. SPI0/CE0 vẫn PROPOSED.

## Inventory

| Thành phần | Tình trạng | Ghi chú |
|---|---|---|
| Raspberry Pi 4 Model B | một board dùng chung bạn cùng nhóm | BCM2711 Cortex-A72; RAM/revision/EEPROM TBD |
| USB flash 64 GB | có | project storage; xác nhận USB boot compatibility |
| Nguồn Pi | có adapter | kiểm tra đúng chuẩn Pi và dòng; không cấp nguồn ngược từ laptop |
| USB-A → USB-C cable | có | không mặc định dùng để truyền dữ liệu/flash USB boot; USB-C Pi 4 chủ yếu nguồn |
| TFT ST7789 2.8 inch | có | module/label/pinout/resolution chưa xác minh; không coi mọi ST7789 giống nhau |
| Breadboard, jumper | có | kiểm tra tiếp xúc; giữ dây SPI ngắn |
| 6 tactile buttons độc lập | tồn kho/model TBD | 4 hướng + select + return, ưu tiên 6 switch độc lập |
| AHT20+BMP280 | có, later | I2C, không MVP |
| INMP441, module audio MAX98367 (tên chưa xác minh), loa | có, no audio | không dùng; xác nhận model nếu phát triển sau |
| NEMA17 | có, ngoài phạm vi | không kết nối trực tiếp GPIO; thiếu driver |
| SD card riêng | không có theo trao đổi | USB-first; nếu EEPROM không hỗ trợ cần phương án mượn SD recovery |

## GPIO map đề xuất — KHÔNG PHẢI SƠ ĐỒ ĐẤU CHÍNH THỨC

| Signal | BCM | Header pin | Direction | Note |
|---|---:|---:|---|---|
| UP | 17 | 11 | input | pull-up active-low |
| DOWN | 27 | 13 | input | same |
| LEFT | 22 | 15 | input | same |
| RIGHT | 23 | 16 | input | same |
| SELECT | 24 | 18 | input | same |
| RETURN | 25 | 22 | input | same |
| SPI0 MOSI | 10 | 19 | output | LCD serial data |
| SPI0 SCLK | 11 | 23 | output | hardware clock |
| SPI0 CE0 (PROPOSED) | 8 | 24 | output | CS if supported |
| LCD DC | 5 | 29 | output | command/data |
| LCD RST | 6 | 31 | output | reset, verify polarity |
| LCD BL | 12 | 32 | optional output | ONLY logic control if rated; otherwise appropriate separate circuit |
| I2C SDA/SCL reserved | 2/3 | 3/5 | bus | future sensors, not enabled by project yet |
| GND | — | e.g. 6 | common | ground connection verified |
| LCD VCC | TBD | TBD | supply | actual module datasheet, not blindly assume 3.3/5V |

GPIO BCM numbering ≠ physical pin numbering. Pinout can change; M1 and M4 validate before M3 freezes overlay. Avoid GPIO0/1 HAT reserved unless explicitly justified. Check no pin conflicts with existing system overlay, SPI0, reserved peripherals. Button switch to GND with pull-up, no direct 5V on GPIO. On 4-pin tactile switch check which terminals are internally common. On press physical level low but logical descriptor (active-low) returns 1. External pull-up optional based on real wiring/noise, not double count active-low inversion in driver. Hardware debounce possible; baseline software delayed work, hardware debounce if supported and tested.

## LCD checklist

Photograph front/back and labels; identify exact controller/module revision, actual active matrix 240×320 or other; glass orientation; RGB/BGR and color order; SPI 4-wire vs 3-wire, CS exposed/tied low, DC/RST and BL pins, regulator/level shifter presence, current limits. Datasheet ST7789 alone does not prove breakout wiring. Confirm supported supply and signal levels, max SPI frequency, timing, reset/sleep out/display on sequence, address offsets for rotation, SPI mode. M4 must test actual output, not assume one init array from Internet. If no MISO, cannot read chip ID reliably. No heavy current/backlight directly from GPIO. Use suitable backlight control transistor/circuit only if warranted. Keep grounds common and wire powered off. No powering motor/audio directly from pins.

## Nghiệm thu phần cứng ngoại vi

T01/T02 xác minh pinout, VCC, BL và an toàn trước đấu ngoại vi. T03b stock USB boot dùng Pi và USB riêng đã xác nhận quyền, có thể chạy trước khi hoàn thành pinout LCD/nút và trước G1/G2. Geometry và binding dùng trong contract cần xác minh tại G2, kết quả vật lý được kiểm thử ở G4.

1. Inventory + label photo + exact datasheets captured, Pi owned/shared usage permitted.
2. Schematic in EasyEDA Web (KiCad alternative), BOM, pinout with header and BCM, power domains; all owners review.
3. Power off before rewire; check continuity/shorts; verify supply rail and common ground before attach.
4. Boot stock OS, check pin ownership/pinctrl and voltage, verify each switch idle/pressed. Do not use competing GPIO tools while custom driver owns pins.
5. Verify LCD with independent driver test after configuration. Start conservative clock from datasheet; capture colors, corners, test pattern; measure performance.
6. Freeze wiring rev; update overlay and hardware interface doc. Take photo and record pinout/timing, not just screenshot of design. Stop if unsafe voltage, unclear BL/VCC, or pin conflict.

## Outputs

hardware/schematic/, hardware/pinout.md, hardware/bom.md, hardware/datasheets.md, tests/hardware/ evidence, hardware interface sign-off. These paths are target repo design, not present hardware files yet.

---

<!-- Source: docs/03_BOOT_DEPLOYMENT.md -->

# 03 — Boot, Deployment & Integration (M2)

## USB boot sequence

Pi 4 Boot ROM in SoC → EEPROM bootloader on board → BOOT_ORDER chooses USB mass storage → boot firmware/config from FAT32 → resolve base DT + overlays, load ARM64 kernel Image into RAM, pass cmdline/DT → kernel init, initramfs theo cơ chế mặc định của OS, mount rootfs ext4 → PID1 systemd → services/udev → custom drivers probe and device nodes ready → app service. Do not confuse logical sequence with every firmware internal microstep; see official Pi EEPROM boot flow for exact version. Boot ROM immutable, EEPROM config shared across storage media, boot files editable. No U-Boot required. Do not flash or change EEPROM without owner's consent, because it affects friend's IoT use too.

Layout dự kiến của USB dự án, dung lượng và phân vùng thực tế TBD: partition 1 FAT32 (firmware, config.txt, cmdline.txt, kernel8.img or explicit custom image, board DTB, overlays/*.dtbo, initramfs theo cơ chế OS); partition 2 ext4 root (arm64 userspace, /usr /etc /lib/modules/<release>, app binary, service). On modern Raspberry Pi OS FAT mount often /boot/firmware; older course uses /boot; use `findmnt`/`lsblk -f`, do not guess mount point. `/` root filesystem vs `/root` home. Kernel code loaded into RAM, not entire rootfs. Modules on rootfs, built-in compiled into Image. ARM64 kernel filename `kernel8.img` convention; custom name only if configured and verified. Keep stock firmware, use matching kernel+DTB+modules. `cmdline.txt` single line with correct root identifier and rootwait if applicable; avoid editing other OS.

## Khảo sát, stock USB boot và khóa môi trường

T03a/T04a xác nhận quyền dùng Pi và USB riêng, nhận diện USB, chuẩn bị backup và chọn stock image để thử. Sau đó T03b stock USB boot và thu log trước G1/G2. T04b dùng log và khảo sát để khóa môi trường tại G1. Lượt này chỉ sửa tài liệu, các thao tác Pi/USB vẫn NOT RUN. [Task và gate](phase0/10_TASKS_GATES.md)

## Initial setup checklist (no destructive commands supplied here)

- Confirm Pi model, USB and adapter, preserve friend's SD/USB. Identify target by model/size/serial, not just `/dev/sdX`. Backup needed data before Imager (writes/erases target). Giữ nguyên EEPROM nếu USB boot hoạt động. Nếu cần sửa, xác nhận riêng với chủ sở hữu.
- Use Raspberry Pi Imager for Raspberry Pi OS Lite ARM64 Stable chính thức, giữ cơ chế initramfs mặc định, record image filename/date/hash and selected boot device. Set unique username, SSH key/secure credentials, network only as required; no default/shared credentials in repo.
- Connect USB (appropriate port), boot, ensure USB selected by current BOOT_ORDER; if unsupported/old EEPROM, consult official recovery workflow, borrow SD if needed. Do not promise USB boot on unverified firmware.
- SSH qua LAN hoặc Wi-Fi, kể cả Ethernet qua router hoặc direct link với cấu hình phù hợp. Host and Pi need compatible IP addressing; direct Ethernet can use static addresses or configured DHCP. No Internet required once artifacts/services installed, but initial downloads/time sync may need network. USB-C cable not a substitute for Ethernet/SSH.
- Verify `uname -m` (aarch64), `uname -r`, `/etc/os-release`, root mount source, SSH connectivity, space, boot config and firmware version. Save baseline logs; note boot paths. Keep known-good USB backup or recoverable files outside Pi.

## Deployment bundle and rollback

M3 produces Image, matching board DTB/DTBO, modules tree, build manifest. M1/M4 provide tested .ko and CLI tests; M5 provides ARM64 app binary + dependencies. M2 verifies SHA256, target arch, release, source commit, config, DT compatibility; install on intended USB only. Prefer backup of boot config, vendor kernel + DTB + modules and known-good custom release. Stage copy without overwriting rollback files; preserve alternate boot entry/config; ensure initramfs policy if OS uses it. Reboot once after kernel changes with owner scheduling; verify exact expected uname, DT binding, root mount, driver status. If failure, stop and restore known-good boot config/image/DTB/modules set from host Linux (USB mounted safely), or use recovery media. Do not blindly overwrite /boot/firmware or /lib/modules. Keep logs before retry. Repeated reboot during others' test forbidden. App-only changes do not require reboot. Kernel module changes stop app, unload only if safe/no open fd, load matching new module, verify. Built-in cannot unload; redeploy kernel and reboot.

## systemd service — LOCKED policy

Một instance, user non-root, group `elt`, udev `0660`. Dùng sudo khi cần quản trị. systemd auto-start với device dependency phù hợp kết hợp bounded retry và readiness thật. Dùng `Restart=on-failure`, delay và rate limit, log vào journal, stop sạch khi SIGTERM. Tên user/unit, dependency cụ thể, timeout/retry/rate limit là TBD. Manual mode dừng service trước app hay test driver. Manual test ở G5, cold boot và restart ở G6, đều NOT RUN.

## Network Boot/NFS — DEFERRED

Tài liệu giữ để tham khảo. Network Boot dùng DHCP/TFTP để nạp boot files, NFS root là filesystem runtime cần server. Hai cơ chế độc lập. Xem [sơ đồ lịch sử](diagrams/12_network_optional.mmd). Q15 ngoài G0–G7 và P0/P1.

Nếu Q15 được mở lại, phần tham khảo cần phân biệt bốn tổ hợp boot media/rootfs. NFS root cần server luôn sẵn sàng và rootfs ARM64 riêng. TFTP phục vụ giai đoạn boot. Mạng thử phải cách ly, chỉ export tới các địa chỉ được phép và tránh phát DHCP trên LAN dùng chung. Cần xác minh hỗ trợ EEPROM, firmware, IP và NFS root của kernel/initramfs, đồng thời giữ đường phục hồi bằng USB. [Nguồn Pi remote access](https://www.raspberrypi.com/documentation/computers/remote-access.html)

## Deliverables

boot/boot-guide.md, boot/config/ (sanitized templates), boot/deploy/ scripts after approval, boot/network/ giữ làm tham khảo (DEFERRED); manifest, backup/restore instructions, SSH/cold boot/systemd test evidence. M2 phụ trách luồng boot/deploy, việc quản lý lịch Pi và quyền SSH theo Q14 PROPOSED.

---

<!-- Source: docs/04_KERNEL_BUILD.md -->

# 04 — Kernel, Device Tree, build system (M3)

## Build architecture

Hỗ trợ Linux Native và Ubuntu WSL2, không yêu cầu host OS đồng nhất. Target Pi ARM64. Dùng build scripts chung. Native compilation on Pi is possible with native GCC, useful for tiny tests; cross-compilation avoids occupying sole Pi and usually faster. WSL2 is Linux environment on x86, not ARM emulator. Cross-compiler executable runs on x86, emits AArch64 object/machine code. Desktop app native compiler emits x86 Windows/Linux code; target app cross compiler uses correct ARM64 sysroot and libc; do not link host SDL or host libc into target binary.

Kconfig declares feature choices (tristate n/m/y), dependencies and defaults; menuconfig helps edit `.config`. Kbuild uses GNU Make, config and per-directory Makefile/Kbuild to choose sources and link targets; GCC/assembler/linker emit machine code. DTC translates DTS into DTB/DTBO; not CPU machine code. App dùng CMake + Ninja và output/cache riêng theo compiler/target. Module Pi dùng build context target và không dùng host kernel headers. Kernel and driver do not use CMake as build system.

## Khảo sát T04a và khóa manifest G1

T04a khảo sát ứng viên OS/kernel và môi trường host/toolchain. M2 thu thông tin board/boot mount/OS qua T03b stock USB boot sau xác nhận Pi/USB riêng. T04b đối chiếu bằng chứng và khóa phiên bản/môi trường tại G1. T06 build kernel baseline theo manifest G1. Custom DT bindings và phần driver phụ thuộc G2. G3 ghi release/build context đã kiểm chứng. [Gate và task](phase0/10_TASKS_GATES.md)

LOCKED Raspberry Pi Linux chính thức, `bcm2711_defconfig` làm nền, đối chiếu stock config, GCC ARM64 prefix `aarch64-linux-gnu-`. Native build trên Pi là dự phòng. Ghi các giá trị TBD khi có bằng chứng: Raspberry Pi OS Lite 64-bit image release/hash, board rev/RAM, firmware version, source URL `https://github.com/raspberrypi/linux`, exact commit SHA/branch (branch not enough), base defconfig, saved config/fragment/hash, localversion/release, architecture `arm64`, cross prefix `aarch64-linux-gnu-`, compiler/binutils version, host distro/WSL, dependency versions (make/bison/flex/libssl/libelf/DTC etc per selected version), build directory, generated headers, Module.symvers, expected kernel image name and boot mount, module signing policy, initramfs policy. Choose supported Pi branch together with M2, use stable/maintained version not necessarily newest. Official instructions for Pi4 ARM64 use `bcm2711_defconfig` and `Image`; do not copy `ARCH=arm`, `zImage`, `kernel7l.img` from P2.1/P2.2.

## Workflow (conceptual, not executed)

1. Prepare Linux host; verify toolchain reports target aarch64-linux-gnu and selected version; store setup script with versions, not full installed tree in Git.
2. Fetch exact source commit, separate output directory (O= recommended); use Pi4 appropriate defconfig and config fragment, record unique release suffix. Confirm storage, USB, ext4, DT, devtmpfs, GPIO/IRQ/SPI and char device functionality. Root USB drivers/filesystem must be accessible at boot, built-in or initramfs; do not arbitrarily turn options off to make kernel smaller.
3. Build `Image`, `modules`, `dtbs`; save logs/errors, exit status, hashes. Install modules into staging root via `INSTALL_MOD_PATH`; no host kernel overwrite. DTB path can vary by source version, verify outputs. Preserve boot firmware.
4. Handoff Image, board DTB, overlays and module tree with manifest. M2 deploys and boots. Check uname -m/r, root mount, DT and hardware detection. If stock self-built kernel cannot boot, do not introduce custom driver yet.
5. Export/publish reproducible build recipe and build context for M1/M4. For external modules use Kbuild with target source/output tree and M= module directory, same ARCH/CROSS_COMPILE. `modules_prepare` alone does not produce Module.symvers when CONFIG_MODVERSIONS is enabled; use full build. Generated headers and symbols must align. `vermagic`/symbol version checks, config, compiler, signing and architecture are distinct; matching release string alone insufficient. No forced load of incompatible modules.
6. Test external module first; use modprobe with dependency index (`depmod`) after installation or insmod for direct controlled test, dmesg and lsmod; probe success and device node existence independent of module loaded status. `class_create` API differs by kernel version; use selected source headers, not copy old video blindly.
7. For built-in, patch/stage custom sources into selected kernel tree, add Kconfig entries and Kbuild rules (tristate where useful), enable `=y`; build all relevant outputs, deploy new matching set, reboot; don't load duplicate .ko. Verify driver matching/probe, device nodes, functional tests and logs, kernel config evidence. In-tree module `=m` also compiled with kernel, but built-in is group's stronger target; teacher wording not necessarily exclusively built-in. Keep module release fallback.

## Device Tree design

DT describes non-self-enumerating hardware, not driver algorithm. Base board DT from Raspberry Pi describes CPUs, memory, buses, pinctrl, controllers and resources. `.dts` human readable, `.dtsi` include, `.dtb` resolved binary, `.dtbo` compiled overlay. Pi firmware applies overlay via boot config (`dtoverlay=`); kernel OF match associates compatible strings with custom platform/SPI driver. Overlay needs symbols/fixups and compatible base. Use DTC via kernel build for include preprocessing or explicit correct DTC options; don't assume standalone dtc understands arbitrary C preprocessor includes. No DT edit required to change core app behavior.

- Button node: compatible `elt,buttons`, sáu named GPIO properties trong overlay nút độc lập; descriptor IDs and index documented, active-low flags, pinctrl pull-up; optional debounce interval property only if driver binding defines it. `gpiod_get`/`devm_gpiod_get...` and OF property names align. `gpiod_to_irq` maps configured input descriptor to Linux IRQ number (not BCM pin). IRQ trigger rising/falling corresponds to electrical edge; logical descriptor handles inversion.
- LCD: enable selected SPI controller, child device với compatible `elt,st7789` trong overlay LCD độc lập, `reg` chip select, spi-max-frequency, DC/reset-gpios, optional backlight according to actual module; configure pinctrl and mode only after verification. Disable conflicting spidev/stock display node at same CS. Kernel binds spi_driver through spi_device and OF match; probe allocates cdev only after ready.
- Existing GPIO/pinctrl/spi/IRQ controller drivers own MMIO; custom drivers must request resources rather than write arbitrary registers. DT flags/pinctrl may differ by kernel, confirm binding. No direct MMIO duplication or user-space spidev as final driver.
- Validate dtb/overlay builds, resolved tree on Pi, exact compatible strings, pinmux, no ownership collision, no duplicate device. If overlay missing or disabled, driver load may succeed but no probe or /dev. Provide readable DT mapping in interfaces/hardware.md. No runtime overlay removal support required in MVP unless designed and tested safely.

## Understanding to bit level

Pinmux through pinctrl chooses alternate function or input; GPIO driver reads/writes MMIO using kernel accessor. BCM2711 GPIO bus address documented 0x7E200000, CPU physical mapping in standard Pi4 range 0xFE200000 (verify DT ranges/revision), virtual mapping via kernel ioremap/resource APIs. GPFSEL registers 3 bits per pin: input/output/alt; GPLEV bank bit reads physical level; GPSET/GPCLR write-one semantics (avoid RMW for set/clear); GPREN/GPFEN configure edge detection, GPEDS event status (W1C), GPIO pull control differs BCM2711 vs older Pi. e.g. BCM17 within GPFSEL1 shift 21; GPLEV0 bit17. Do not claim driver must write these directly. SPI core schedules spi_message/spi_transfer; controller driver selected by DT (SPI0 typically spi-bcm2835 on Pi4) configures CS/status/control, CLK divider, FIFO, IRQ/DMA paths as supported by exact source. Trace actual source, not assume DMA always on. ARM64 does not change 32-bit peripheral registers. Use `u32`, `readl/writel`, ordering/locking; `volatile` alone not synchronization; ioremap does not reserve exclusive ownership. P2.5 raw example educational only, not production path.

## Deliverables

kernel/configs/, kernel/patches/, kernel/overlays/, kernel/build/ (scripts/manifests only in Git, build output ignored), kernel/kernel-version.md, DT overlay source and compiled artifact staging, release SHA256 manifest, notes for M1/M4/M2, evidence stock/custom/built-in boot. Các phiên bản chính xác chưa xác minh vẫn TBD đến G1. Kết quả thực tế của build ghi tại G3.

---

<!-- Source: docs/05_BUTTON_DRIVER.md -->

# 05 — Custom Button Driver (M1)

## Requirement and decisions

Custom kernel character device; GPIO descriptor API, hardware IRQ both edges, DT overlay, debounce in kernel, State + Notification, one-byte stable state. No event FIFO/history. Application interprets short/hold/repeat/chords. Driver does not know UI screens. A (state only) requires periodic read, B (FIFO) preserves history but may replay stale inputs after freeze; C keeps current state with notification, coalesces intermediate transitions by design. A/B/C are UAPI choices, all can use IRQ and debounce. C selected because UI cares current state and avoids replay; no guarantee every short tap seen. CPU speed alone doesn't guarantee delivery (scheduling/blocking SPI/IO). A 20ms debounce filters physical bounce, not app stalls.

## Logical states and flow

Electrical idle high, press low (LOCKED pull-up, ưu tiên pull-up nội, switch nối GND). GPIO controller senses edge, GPIO irqchip and interrupt controller dispatch Linux IRQ to registered handler. IRQ handler should do minimal safe work: schedule/restart per-button delayed work, return, no sleeping/busy delay; use kernel workqueue timer support, not user-space timer. Debounce worker reads logical GPIO through descriptor API in sleepable context (`gpiod_get_value_cansleep` if needed). Each physical edge restarts debounce window; at expiration sample latest value, compare stable bit; update bit and change generation once only if changed. If edge occurs during sample/publication, coordinate per-button generation/deadline to avoid publishing stale sample or losing reschedule. Re-read or reject stale work, test both edges and concurrent buttons. Q08 khóa mặc định ban đầu 20 ms, M1 chỉnh sau test và ghi lý do; a 20ms pulse may be filtered, not guaranteed captured. Giữ delayed work riêng cho từng nút theo Q08. No 20ms sleep inside hard IRQ. Both edges mean holding creates no extra IRQ; driver state remains pressed.

## Lifecycle

Probe via DT compatible → validate six GPIO resources → configure input/pull via pinctrl → initialize state, locks, wait queue, work structs, IRQ mappings → register IRQ both edges (ensure no interrupt hits uninitialized state) → reconcile initial state after enabling IRQ to avoid setup race → register char device and publish node only when ready. Error unwind reverse order; never expose half-initialized state. `devm_` resources where suitable but explicit cancel/sync ordering still required. Registration may use dynamic major/minor and cdev/class/device_create (or miscdevice if approved and learning goals still met). Proposed cdev style matches P2.4. Define `owner`, `open/release`, `read/poll`, no writes. No hardcoded major/GPIO numbers.

When remove/unbind: mark dying, prevent new opens, wake waiters with hangup/error, stop/synchronize IRQ, cancel delayed work synchronously (ensure no requeue), unregister cdev/device; retain backing state for any open fd until reference count permits free. Devm alone does not guarantee open-fd lifetime. Single Reader đã khóa, with refusal to unload while app active; still handle unbind safely. Avoid sleeping with spinlock or copying to user inside hard IRQ. Module ref prevents unsafe unload, but device unbind independent of module refs. On shutdown stop input operations safely.

## Data and notification (see contract)

`state` u8, reserved bits 6–7 zero, `generation` kernel-side u64 change counter or equivalent (not part of 1-byte UAPI), per-open `seen_generation` and initial unread flag. Protect state+generation snapshot atomically with lock; 6 workers may update concurrently. No lost bit updates due read-modify-write race. Poll registration with `poll_wait()` before checking generation/readiness; after stable state change publish under lock then wake wait queue outside lock as appropriate. Read snapshot in process context; copy_to_user outside spinlock; acknowledge only snapshot generation after successful copy so changes while copying remain pending. Concurrent calls on same fd either serialize or document single-threaded reader. Poll should remain readable while new generation pending; wake is not event queue; if press+release before read, returns final state, maybe same as previous, no synthetic action. No wake on unchanged stable sample. Return readiness on first open (initial snapshot), including held keys. Error signals and cleanup specified in 08.

## Edge examples

- Initial idle 0x00, UP press after debounce 0x01; UP held, no new IRQ; SELECT pressed while UP held 0x11; release UP 0x10; release SELECT 0x00.
- Active-low physical pin 0 maps logical pressed 1 via descriptor. Do not manually invert twice.
- App blocks writing LCD, UP press+release occurs: generation increments twice, current state 0x00; poll ready, read final 0x00; app compares state, does no action. Sau stall, áp dụng release gating cho phím đang giữ.
- `poll()` sleeps while no pending state, may return on timeout/interrupt; app must check timers even if continuous input. Unlike GPIO polling, it needn't repeatedly sample physical GPIO. `read()` snapshot available independently; can read for diagnostics or resync. `poll()` readiness reflects unseen state version, not a count of events.

## Test without LCD

CLI tool reads initial byte, waits with poll timeout, prints timestamped stable mask and transitions; test all 6 individually, combos, long hold, bounce, rapid press/release, sleeping process, continuous unchanged state, missed intermediate press intended behavior, second open policy, invalid read size, failed copy and removal if supported, repeated load/unload with no leaks. Use scope/logic analyzer if available, compare GPIO waveforms to driver logs; absence of visual repeat not proof no IRQ storm. No test results yet.

## Knowledge and outputs

Trace DT→platform device→probe→gpiod→gpiochip/pinctrl→GPLEV/edge registers→irqchip→generic IRQ→ISR→delayed work→lock+state→wake→scheduler→poll/read→VFS→copy_to_user. Explain MMIO physical/bus/virtual distinction, active-low and bitmask, concurrency, process vs IRQ context, timer/workqueue, why no replay. Deliver drivers/buttons/ source/Kbuild/Kconfig contribution, CLI test, DT property requirements, UAPI sign-off, logs and test evidence.

---

<!-- Source: docs/06_LCD_DRIVER.md -->

# 06 — ST7789 Custom Display Driver (M4)

## Design

Hardware SPI via Linux SPI Framework, not software bit-bang or userspace spidev. Custom `spi_driver` binds DT SPI child, obtains DC/RST/optional BL GPIO descriptors, initializes ST7789, accepts full-frame write via custom char device. Driver performs hardware commands, not fonts/menu. SPI controller driver remains existing kernel component (SPI0 on Pi4 typically spi-bcm2835; verify selected DT/controller source). SPI core handles message/transfer dispatch, controller configures registers/clock/FIFO/IRQ or DMA. Data direction MOSI → panel; SCLK clocks; CS selects; DC selects command/data; RST resets; optional BL controls backlight if hardware supports. No automatic verification of actual pixels from write success (SPI often write-only).

P0 giữ backlight luôn bật nếu module và mạch cấp nguồn cho phép. PWM ngoài phạm vi bắt buộc. VCC/logic, BL, CS/DC/RST, RGB/BGR, rotation/offset, init sequence, geometry và SPI timing đều cần xác minh. SPI0/CE0 là PROPOSED, bắt đầu từ clock thấp hợp lệ theo datasheet. [Checklist](hardware-survey.md) · [Benchmark](../tests/benchmark-plan.md)

## Probe/lifecycle

Resolve DT compatible and `spi_device`, validate CS/mode/frequency/dimensions and resources; configure DC/RST output safe states, optional BL regulator/control only if actual board supports; setup SPI parameters and call appropriate setup; allocate frame buffer and mutex, initialize device with datasheet-required reset and delays; keep display/backlight safe until ready; publish /dev/project_lcd only after successful init. If initialization fails, return error, unwind resources in reverse. Probe may defer for unavailable GPIO/regulator. Do not bind conflicting spidev or stock display driver. Use validated module/controller timing, not random init array from another breakout. Remove marks device offline, prevents new writes, waits in-flight transfer to finish, disables screen/backlight if supported, unregisters cdev, frees only when fd lifetime safe. Module vs built-in difference in lifecycle registration not UAPI. Use managed resources responsibly; do not access stale pointer after unbind.

## Initialization sequence outline (not exact code)

Hardware reset / optional software reset, wait prescribed timing; sleep-out, pixel format (RGB565 16-bit per pixel), orientation/MADCTL and RGB/BGR, power/porch/gamma settings if required by module, address mapping/offsets, display on, optional initial clear/backlight. Consult real ST7789 variant and datasheet before selecting values. Typical commands CASET (0x2A), RASET (0x2B), RAMWR (0x2C), COLMOD (0x3A), MADCTL (0x36) are learning anchors, not full init sequence. Landscape logical width 320 height 240 provisional; many panels native 240×320. Address window endpoints inclusive; offset/orientation depends on module. RGB/BGR mapping verified with red/green/blue, corners and text. DC/RST timing and CS behavior during chunking must meet panel requirements. If CS not exposed/tied low, evaluate exclusive bus and transfer framing; do not assume CE0 works.

## Full frame pipeline

App graphics uses canonical RGB565 pixels (numeric u16 values, R5:G6:B5). Pi backend serializes high byte then low byte; host endian little does not change wire contract. Pixel order row-major, top-left, x increases across, then y. For 320×240, bytes=153600 (150 KiB). Full-frame write exactly one complete wire buffer. Driver checks size and online state, copies from user into kernel buffer before hardware I/O, serializes concurrent writes with mutex or exclusive open (LOCKED Single Writer), sets logical window mapped to physical panel, sends RAMWR and pixel data, chunks as controller max transfer/message and panel continuity allow. Use SPI core `spi_sync`/related APIs, ensure buffer lifetime and DMA suitability; not assume `spi_write` handles any size. Ensure DC not changed mid-transfer; send command/data under serialization; SPI bus arbitration as needed, avoid unnecessary bus lock held during long sleep. If separate transfers deassert CS, verify controller/panel semantics; keep command/data framing or continuation as required. Do not manually write controller registers while kernel owns it.

Một request có `count = 0` trả 0 và không phát SPI command hoặc pixel data. Một frame hợp lệ trả số byte đầy đủ khi transfer đồng bộ thành công (153600 chỉ khi geometry 320×240 được xác nhận). Xử lý lỗi validation/copy/transfer theo contract. Physical pixels may be partly updated on transfer failure; app retries complete frame when safe, not continuation at byte offset. `write()` may block for SPI transfer, not an atomic screen swap; tearing possible. No guarantee real-time latency. Partial update after MVP via versioned extension (do not overload raw frame length silently). Use `read` unsupported for display unless later contract. No screenshot/readback assumed.

## Timing / performance

Bits per frame = 320×240×16 = 1,228,800. At example 32MHz theoretical 38.4ms per frame, max ~26.0 fps ignoring overhead; at 16MHz ~76.8ms and 13.0 fps. Actual clock TBD from module and wiring, measure write wall-time and CPU use. Do not claim 64bit doubles SPI speed. Redraw only when dirty and cap UI refresh; system monitor ~1s update proposed; clock can update per second, stopwatch refresh bounded. Full-frame render + serialize + kernel copy + SPI time add latency. Avoid a backlog of frames; latest UI state rather than replay. Optional later use partial dirty rectangles, DMA via framework if supported; no complex asynchronous pipeline before stable P0.

## Test without buttons/app

CLI test generates known frame bytes and writes /dev/project_lcd; black/white/red/green/blue, color bars, quadrant labels/corner patterns/checkerboard to verify pixel order, offsets, rotation, clipping and RGB/BGR. `0xF800` red wire `F8 00`; `0x07E0` green `07 E0`; `0x001F` blue `00 1F`. Kiểm thử riêng zero-length trả 0 và không có SPI transfer. Test kích thước dương thiếu/thừa, invalid pointer/copy failure, concurrent writer policy, transfer error/log, removal safety, multiple sequential full frames, sustained updates, measured latency. Use actual photo/logic analyzer when available; no fake PASS. Test built-in again. Confirm no unexpected reset/current draw. Deliver drivers/st7789/, test CLI, DT property spec, validated init/timing, UAPI sign-off and evidence.

---

<!-- Source: docs/07_APPLICATION.md -->

# 07 — Application, graphics and backend (M5)

## Structure and dependencies

**LOCKED C17** cho app. C17 là bản hiệu chỉnh C11, đủ cho dự án và có hỗ trợ rộng từ compiler hiện đại. Giữ yêu cầu tương thích ở C17. Kernel driver theo chuẩn và coding style của kernel đã chọn. CMake chooses build target at configure time; native desktop Windows/Linux with SDL2, ARM64 Pi with target libc/sysroot and no SDL2 requirement. `application/core/` event loop/app state/navigation/input policy/time, `graphics/` framebuffer + primitives/font, `apps/` menu/monitor/clock/timer/test, `platform/pi/` and `platform/desktop/` backend. All core/graphics/app modules depend only on common API, not SDL headers, Linux paths or device fds. Pi backend uses read/poll/write and system metrics; desktop backend maps keys to same state, uses SDL texture and window, mock/adapted metrics clearly labeled. SDL2 is not a CPU/kernel/SPI emulator, only validates UI and behavior. No C++/LVGL for baseline. App dùng CMake + Ninja, SDL2 từ package manager. Desktop Windows dùng MSYS2 UCRT64 GCC, Linux dùng GCC native, Pi dùng GCC ARM64 và sysroot khớp OS. Tách build directory/cache theo target và compiler. Phiên bản cụ thể và phiên bản tối thiểu đã test vẫn TBD. If desired native Pi build can use CMake/GCC on Pi. Keep compiler warnings and tests for both.

## Common backend contract (draft; no actual C code)

| Operation | Input | Output/behavior |
|---|---|---|
| platform_init | config | context or error; initial button snapshot; frame dimensions |
| wait_input | timeout or deadline | ready/timeout/error/quit; no busy loop; returns latest snapshot on ready |
| get_input_state | context | logical stable six-bit mask; initial/resync |
| present | canonical full-frame buffer | success/error; Pi serializes high byte first, SDL renders correct texture values |
| get_metrics | context | CPU/RAM/temp/storage/uptime/arch/kernel data + validity flags |
| monotonic_time / wall_time | context | elapsed monotonic timestamp / date-time |
| shutdown | context | release device fds/window/renderer/texture/resources |

API names illustrative not final ABI. Keep frame dimensions constants agreed with UAPI. Desktop conversion must not just upload high-byte-first bytes as host-native SDL RGB565 without conversion; canonical u16 values and backend-specific serialization avoids endian mistake. Use SDL events, keydown/keyup, ignore SDL auto-repeat for raw state because core handles repeat; map arrows→directions, Enter→SELECT, Esc→RETURN; support combinations, clear state on focus loss, handle close/quit. Simulate coalescing policy for tests (latest state, no historical queue replay); do not claim exact Linux IRQ/debounce simulation. SDL window resizing can scale nearest neighbor, logical buffer theo geometry G2 (320×240 dự kiến); verify orientation. SDL video operations main thread where required.

## Event loop and input policy

Initialize platform/graphics/app state, read initial buttons, suppress action on held keys until release if required. Compute next monotonic deadline for UI refresh, timers, hold/repeat, metrics. Wait for device readiness or timeout (Pi poll; desktop SDL event wait with timeout). Read stable state snapshot if new, compare old/new, update per-key press/release timestamps; process timers every iteration (including input wake), not only timeout, otherwise continuous input starves clock. Decide actions according to active screen. Use monotonic time for durations; wall clock for current date/time. Redraw dirty frame only; synchronous present may block, so after return recompute elapsed time/deadlines and resync if stalled; do not replay missed repeat ticks or input history. Khi đổi màn hình, chặn nút đang giữ đến lúc nhả. On slow recovery choose discard stale action, require release for held keys; stall threshold TBD. State+notification cannot reconstruct missed transitions; if press/release ended before read, ignore. On poll/read errors or missing driver, log, bounded retry or terminate gracefully; do not spin. Use one event loop initially; no extra threads until profiling shows need. Signal handling for clean stop; no complex operations in signal handler.

### Input policy — LOCKED

- Dùng monotonic clock và keyboard repeat cho UP/DOWN/LEFT/RIGHT. Hold khởi đầu **500 ms**, chu kỳ repeat **33 ms**. M5 có thể tinh chỉnh sau test. Ngừng repeat khi nhả. SELECT và RETURN không repeat.
- Sau stall hoặc đổi màn hình, resync snapshot mới và release gating cho phím đang giữ. Không replay input cũ hay catch-up repeat. Ngưỡng stall cụ thể TBD. Tách update UI khỏi render và gộp thay đổi vào frame mới nhất.
- Hardware Test dùng nhấn RETURN bình thường để kiểm bit và giữ liên tục **2 giây** để thoát. Các màn hình khác dùng RETURN quay lại như thường. Keyboard repeat và thời lượng giữ thoát đều NOT RUN.
- Debounce ở driver. Hold/repeat và action ở app, dùng thời điểm quan sát stable state.

## Graphics

Allocate 320×240 u16 RGB565 buffer (153600 B provisional); clip all pixel writes, verify x,y range and multiplication/array length; primitives clear, set pixel, line, rectangle outline/fill, bitmap font/character/string, color conversion RGB888→RGB565 by quantization R>>3/G>>2/B>>3. Use known red F800 green 07E0 blue 001F. Keep pixel storage canonical host-native integer; wire serialization in Pi backend; font licensing/source recorded; simple ASCII first, Vietnamese font optional if feasible, no huge dependency. Dirty flag means entire frame needs redraw; partial update later. No UI or graphics logic inside kernel. Drawing tests on host, test out-of-bounds, clipping negative coords/edge cases, text length. Do not rely on exact desktop scale to validate real panel.

## Feature specification

| Module | Minimum behavior | Input / output | Notes |
|---|---|---|---|
| Main Menu | select among System Monitor, Clock & Timer, Hardware Test; return to menu | state/actions→selected screen | no game menu entry until implemented; current item highlight |
| System Monitor | CPU, RAM, SoC temp, storage, uptime, kernel release, architecture | Linux metrics→formatted display | show N/A when unavailable; no new sensor driver |
| Clock | local time/date | REALTIME→HH:MM:SS/date | Pi4 no battery RTC; NTP/manual; timezone configured |
| Stopwatch | start/pause/resume/reset | MONOTONIC→elapsed | accumulate paused duration; don't depend on refresh frequency |
| Countdown | set duration, start/pause/reset, visual completion | MONOTONIC deadline→remaining | no buzzer/audio; visual indicator; do not underflow |
| Button Test | 6 states + hex/binary mask | current raw logical stable state | show pressed before/after; nhấn RETURN để kiểm, giữ 2 giây để thoát |
| LCD Test | solid colors, corner markers, patterns | generated frame→display | cycle pattern using button; visual proof needed |
| Driver Status | open/read/poll/write diagnostics and known failure | backend status→text | do not claim GPIO/SPI hardware OK solely from open/write; desktop simulation label |
| Performance Test | measure synchronous frame transfer | monotonic elapsed→ms/frame/FPS estimate | proposed P1, not benchmark yet |

System Monitor: `/proc/stat` cumulative CPU counters sampled twice; usage = non-idle delta / total delta; decide idle+iowait interpretation, avoid double count guest times; handle first sample and counter reset. `/proc/meminfo` MemTotal and MemAvailable (used=total-available), units; thermal zone type + temp (often millidegrees), don't assume thermal_zone0 blindly; `statvfs` usage of actual root mount, distinguish available vs free reserved blocks; `/proc/uptime`; `uname()` arch/kernel; network IP optional. Linux backend real data; desktop Windows mock or OS-specific adapter, not Linux /proc assumption; label SIMULATED. Refresh metrics about once/sec proposed, handle parse failures and invalid values. No shell command injection or unnecessary root permissions.

## Deployment and tests

Build native SDL executable for each host, Pi executable with ARM64 sysroot/library versions matching target; verify `file`/ELF architecture and required libs; no host libs. Manual run first; M2 adds systemd service. One instance owns fds. App chạy non-root với group elt và udev 0660. Dừng service trước manual run. Host unit tests for bitmask/actions/clock logic/graphics, integration with SDL keyboard and focus loss, mock coalescing/slow present/error; then Pi real tests. App may develop before kernel/driver using contract. Deliver source, CMake config, build instructions, desktop binary and ARM64 binary in release artifacts (not committed), tests, usage guide, screenshots/photos of real results later.

---

<!-- Source: docs/08_INTERFACE_CONTRACTS.md -->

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

Owner M1 supplies validated pin map and electrical info. M4 supplies SPI mode/CS/max frequency, RST/DC/BL polarity, reset sequence and actual geometry. M3 writes/reviews overlay (hai overlay độc lập, Button `elt,buttons` và LCD `elt,st7789`). Button dùng sáu named GPIO properties. Tên property, phandle, pinctrl, polarity, SPI child reg và frequency còn TBD G2. M1/M4 driver property names exactly match overlay. Confirm no conflicts with spidev, existing GPIO keys, other Pi user. Pin changes update hardware.md + overlay; logical key bits remain invariant. Do not use Pi pinout from old example GPIO0. TBD giữ đến khi có bằng chứng thực tế. Các tên file và vị trí được mô tả trong [kernel/overlays](../kernel/overlays/README.md).

## Build artifact contract

Manifest fields: release ID, target board/arch, source commit, config hash, toolchain exact version/prefix, kernel release, boot image name/hash, board DTB and overlays/hashes, module directory, module vermagic/hash, build context path or reproduction recipe, app binary hash/arch/dependencies, source PR/commit, boot config changes, rollback release, owner/date and test evidence. M3 provides generated headers, Module.symvers, exact .config and kernel release; external modules built against matching output. M2 verifies before deploy. Stage directories on host and verify USB identity; never install into host `/lib/modules` by mistake. Source code in Git, large artifacts stored separately with manifest. Never include SSH private keys/passwords.

## Common backend parity

Common C API (proposed names in 07); core sees stable state, time, metrics validity, present success/error. SDL2 backend maps press/release/focus loss to state, no hardware debounce exact timing, no kernel IRQ. Pi backend poll+read latest state; app non-root, group `elt`, udev `0660`; serializes wire frame; system monitor obtains OS APIs; SDL mock metrics labeled. Both honor input resync and no repeat backlog. Common tests on desktop + Pi. API name changes permitted before sign-off, not after without PR.

---

<!-- Source: docs/09_TEAM_REPO_TOOLS.md -->

# 09 — Team, repository and toolchain

## Phương án B (LOCKED)

| Member | Primary | Independent work | Needs / handoff | Completion evidence |
|---|---|---|---|---|
| M1 | T1 + Button driver T4 | BOM, schematic, pinout, IRQ/debounce/state design, code after gate | hardware spec→M3/M4; UAPI→M5; matching build tree from M3; Pi slot from M2 | wiring photos, validated pinout, button .ko, CLI tests, built-in contribution |
| M2 | T2 + integration | USB OS setup, SSH, backup/rollback, deploy scripts, systemd | gets kernel bundle M3, drivers M1/M4, app M5 | boot logs, release manifest, known-good fallback, integrated demo |
| M3 | T3 kernel/build/DT | freeze version, stock self-build, reproducible tree, overlay | gets pin/compatible specs M1/M4; supplies build context to drivers and image to M2 | uname/custom kernel logs, config/hash, DTB, modules, built-in config evidence |
| M4 | T4 LCD driver | ST7789 datasheet/init/transfer/frame contract and CLI tests | actual wiring M1; build context M3; frame contract M5 | colors/corners/pattern photos, timings, .ko, built-in contribution |
| M5 | T5 app/graphics | SDL2 native build and mock, app modules, graphics and Pi adapter | UAPI from M1/M4; target libc/sysroot from M3/M2 | native demo, ARM64 binary, integration logs, functionality tests |

Q14 PROPOSED giao M2 quản lý Pi, lịch/SSH và stable release. Owner chịu trách nhiệm lỗi thành phần. Tên thành viên, lịch và quyền vẫn TBD. Everyone documents own subsystem and prepares viva. Balance workload by sharing independent test/report review; M5 has significant UI scope, avoid optional game. Owners not actual named assignments yet. Each change to hardware/ABI/version requires affected owners approval.

## Target repository tree (confirmed visual structure; not created)

```text
Embedded-Linux-Terminal/
├── hardware/
│   ├── schematic/
│   ├── pinout.md
│   ├── bom.md
│   └── datasheets.md
├── boot/
│   ├── boot-guide.md
│   ├── config/
│   ├── network/
│   └── deploy/
├── kernel/
│   ├── configs/
│   ├── patches/
│   ├── overlays/
│   ├── build/
│   └── kernel-version.md
├── drivers/
│   ├── buttons/
│   ├── st7789/
│   ├── Kconfig
│   └── Makefile
├── application/
│   ├── core/
│   ├── graphics/
│   ├── apps/
│   ├── platform/pi/
│   └── platform/desktop/
├── interfaces/
│   ├── buttons.md
│   ├── display.md
│   └── hardware.md
├── tests/
│   ├── hardware/
│   ├── drivers/
│   └── integration/
├── docs/
│   ├── architecture.md
│   ├── progress.md
│   └── report/
├── README.md
├── .gitignore
└── .gitattributes
```

CMakeLists and scripts within existing owning directories are planned implementation additions, not yet present on FigJam tree. Place target manifest and DT overlay under kernel/ or drivers/ after agreement; define path in PR. This documentation package is not a new Git repo; handoff docs may be copied into docs/ after review. No full upstream Linux source, USB disk image, build output, .ko, binaries, generated object files, secrets in Git. Track exact kernel commit/patch and reproducible recipe. Git ignore generated and host-specific files; LF for scripts/kernel source, consistent encoding UTF-8, .gitattributes. Feature branches per task, PR review by affected owners, no force-push main. Small commits, record tests and changes; integration release tag only after checks. Do not use same GitHub account/password among teammates. Use protected main if available.

## Điều phối theo phụ thuộc

M2 thu bằng chứng stock USB boot T03b sau xác nhận Pi và USB riêng ở T03a. M2/M3 dùng khảo sát T04a và log T03b để khóa manifest tại G1. M3 có thể build kernel baseline theo G1. Custom driver/overlay và phần app dùng contract đã duyệt tại G2. M5 chủ động khảo sát host và phần desktop độc lập theo scope đã duyệt. Hẹn lịch Pi trước mỗi lượt dùng thiết bị. [Gate và task](phase0/10_TASKS_GATES.md)

## Môi trường theo vai trò (Q04/Q11)

| Owner | Host được hỗ trợ |
|---|---|
| M1 Hardware/Button | Ubuntu WSL2 hoặc Linux Native |
| M2 Boot/Deployment/Integration | Ưu tiên Linux Native |
| M3 Kernel/Build | Ubuntu WSL2 hoặc Linux Native |
| M4 LCD | Ubuntu WSL2 hoặc Linux Native |
| M5 App/Graphics | Windows Native qua MSYS2 UCRT64 GCC, Ubuntu WSL2 hoặc Linux Native theo target |

Dùng build scripts chung và build context Pi do M3 cung cấp. Mỗi compiler/target có build directory và CMake cache riêng. SDL2 qua package manager, C17 + CMake/Ninja cho app.

## Tool matrix

| Tool | Win11 | Linux | Layer | Function | Need |
|---|---|---|---|---|---|
| VS Code | native | native | all | edit/debug source/docs | recommended |
| Git/GitHub | native/web | native/web | all | history, PR, branches | required workflow |
| FigJam | web | web | all | editable architecture | design |
| Markdown/Mermaid | native/web | native/web | all | textual docs/graphs, AI readable | required docs |
| EasyEDA Web | web | web | 1 | schematic, wiring reference | recommended |
| KiCad | native | native | 1 | alternative schematic | optional |
| Multimeter/logic analyzer | hardware | hardware | 1,4 | verify signals/power/timing | if available |
| Raspberry Pi Imager | native | native | 2 | flash target USB OS image | P0 |
| GParted | Linux native/live | native | 2 | inspect/manage partitions (destructive operations caution) | as needed |
| SSH/SCP | native | native | 2–5 | remote shell, transfer artifacts | P0 |
| dnsmasq | native Linux preferred | native | 2 | DHCP/DNS/TFTP options | DEFERRED |
| TFTP server | native Linux preferred | native | 2 | serve boot files | DEFERRED |
| NFS server | native Linux preferred | native | 2 | remote root filesystem | DEFERRED |
| GCC / binutils | WSL or native app compiler | native | 3–5 | compile/assemble/link | P0 |
| ARM cross compiler | WSL2 | native | 3–5 | host x86→target arm64 | P0 |
| GNU Make | WSL2 | native | 3–5 | execute Makefile rules | P0 |
| Kconfig/Kbuild | WSL2 kernel tree | Linux kernel tree | 3,4 | config and kernel/module build rules | P0 |
| DTC | WSL2 | native | 2–4 | DTS→DTB/DTBO | P0 |
| CMake | native | native | 5 | generate app build rules | P0 |
| Ninja | native | native | 5 | rule executor cho CMake | app baseline |
| SDL2 | native | native | 5 | window, texture, keyboard mock | P0 desktop |
| GDB | native/WSL | native | 5 | app debugging | recommended |
| insmod/modprobe/rmmod | on target Pi | on target Pi | 4 | load/unload modules | P0 |
| dmesg/lsmod/modinfo/uname/pinctrl | on target Pi | on target Pi | 2–4 | inspect kernel/driver state | P0 |
| systemd/journalctl | on target Pi | on target Pi | 2,5 | service and logs | P1 |

Linux Native phù hợp cho các tác vụ trực tiếp với USB. WSL2 phù hợp cho build. Desktop Windows dùng MSYS2 UCRT64 GCC, desktop Linux dùng native GCC. Pi dùng ARM64 GCC cross-compiler và sysroot từ OS đã khóa. Không trộn compiler, cache hay thư viện host vào target.

---

<!-- Source: docs/10_TASKS_GATES.md -->

# 10 — Nhiệm vụ, gate và lịch đề xuất

**G0 đã duyệt** phạm vi và kiến trúc cấp cao. Trình tự chính là **G0 → khảo sát → stock USB boot và ghi nhận thực tế → G1 khóa phiên bản → G2 duyệt contract**. Sau đó, triển khai từng thành phần theo phụ thuộc của task. T01, T03a và T04a có thể khảo sát song song. Việc độc lập như rà tài liệu, kiểm tra host, chuẩn bị schematic và lên kế hoạch desktop không chờ gate của nhánh khác. Cập nhật hiện tại chỉ gồm tài liệu. [Tiến độ](progress.md) · [Sơ đồ gate](diagrams/10_gates.mmd)

| Mốc | Tiêu chí | Owner | Công việc sử dụng kết quả |
|---|---|---|---|
| G0 — Kiến trúc và phạm vi | ADR cấp cao và phạm vi được duyệt, T00 đã ghi nhận. Không gán PASS kiểm thử cho phê duyệt phạm vi | Cả nhóm | Khảo sát và lập kế hoạch |
| Chuẩn bị stock USB boot | Xác nhận quyền dùng Pi và USB riêng, nhận diện đúng USB, chuẩn bị backup và chọn image stock để thử | M2, M3 hỗ trợ image | T03b được thực hiện trước G1/G2 khi đủ điều kiện sử dụng thiết bị |
| G1 — Khóa phiên bản và môi trường | T04b chốt OS image/hash, stock kernel, mount/initramfs, kernel commit/config/release dự kiến, host, toolchain, sysroot và recipe build context theo khảo sát và log stock boot. T06 tạo context và G3 xác minh trên target | M2/M3, M5 phối hợp môi trường app | Build target theo manifest đã khóa |
| G2 — Interface Contract | Owner xác minh pinout, LCD geometry, DT details, phần lifecycle/backend còn TBD và đối chiếu UAPI, quyền đã khóa. Review manifest bàn giao và chính sách branch. Xác nhận framework với giảng viên trước phần driver liên quan | Owner liên quan | Driver, overlay và phần app/backend phụ thuộc contract đã duyệt |
| G3 — Nền tảng target | Self-built ARM64 kernel boot, rollback và build context tái lập. SDL skeleton được theo dõi song song ở T08, có thể hoàn thành độc lập | M2/M3, M5 phụ trách desktop | Test driver trên Pi cần nền tảng target |
| G4 — Modules | Hai custom module được kiểm thử độc lập với CLI, DT/probe đúng và không xung đột | M1/M3/M4, M2 điều phối | Tích hợp Pi và built-in |
| G5 — MVP | Pi app chạy thủ công với device files thật, chức năng P0 đạt, có test SDL và lỗi/resync | M2/M5 và các owner | Bản demo MVP và các việc tùy chọn khi còn thời gian |
| G6 — Built-in và auto-start | Hai driver built-in, cùng UAPI qua regression, systemd và chạy thủ công, có rollback | M2/M3 và các owner | Bản demo nâng cao |
| G7 — Freeze và báo cáo | Freeze, bằng chứng, đóng góp, báo cáo và diễn tập | Cả nhóm | Nộp và demo |

Giữ phần cứng ngoại vi chưa xác minh ở trạng thái TBD trước khi đấu dây liên quan. Nếu giảng viên yêu cầu raw MMIO, dừng phần driver bị ảnh hưởng để nhóm xem xét ADR. Nếu stock boot lỗi, ghi bằng chứng, kiểm tra recovery theo quyền đã xác nhận và giữ nguyên media dùng chung. [Boot guide](../boot/boot-guide.md) · [TBD theo mốc](phase0/13_TBD_RISKS.md)

## Backlog theo task ID

T03 gồm chuẩn bị (T03a) và stock boot (T03b). T04 gồm khảo sát môi trường (T04a) và quyết định khóa phiên bản (T04b). Các gate công nhận đầu ra của task, nên task tạo bằng chứng để qua gate không phụ thuộc vào chính gate đó.

| ID | Owner | Công việc | Phụ thuộc | Đầu ra |
|---|---|---|---|---|
| T00 | Cả nhóm | Duyệt phạm vi và ADR cấp cao | — | Phê duyệt phạm vi G0 |
| T01 | M1/M4 | Kiểm kê, lấy ảnh nhãn và datasheet Pi/LCD/nút | G0 | Dữ liệu hardware cho các task liên quan |
| T02 | M1, M3/M4 review | Schematic, pinout, BOM và kiểm tra an toàn | T01 | Hardware/DT facts cho T05 và đấu dây liên quan |
| T03a | M2 | Xác nhận quyền dùng Pi/USB riêng, nhận diện USB, khảo sát firmware/nguồn và chuẩn bị backup | G0 và lịch dùng Pi cho phần cần thiết bị | Xác nhận quyền/thiết bị và kế hoạch chuẩn bị stock boot |
| T03b | M2 | Stock USB boot, thu log boot/OS/rootfs và kiểm tra SSH | T03a đủ điều kiện và image thử từ T04a | Log thực tế cho G1 và baseline phục hồi |
| T04a | M2/M3, M5 hỗ trợ | Khảo sát image OS, kernel candidates, host, toolchain, sysroot và desktop tools | G0 | Image để thử và dữ liệu khảo sát, chưa khóa phiên bản |
| T04b | M2/M3, M5 hỗ trợ | Đối chiếu khảo sát với log stock boot và khóa môi trường | T04a, T03b, dữ liệu board cần cho target | Manifest G1 |
| T05 | Các owner | Đối chiếu UAPI đã khóa, xác minh pinout/geometry/DT và duyệt chi tiết TBD của backend/lifecycle/bàn giao | G1, phần T02 và TBD liên quan từng contract | Contract G2 |
| T06 | M3 | Self-build baseline kernel, board DTB và modules | G1 | Build bundle và build context |
| T07 | M2/M3 | Deploy baseline custom kernel, xác minh boot và rollback | T03b, T06 và quyền deploy | Evidence G3 |
| T08 | M5 | Core/graphics và SDL skeleton native. Mock/backend phụ thuộc semantics dùng contract đã duyệt | Host phù hợp. Phần độc lập chạy theo scope đã duyệt, phần theo contract dùng T05 | Native skeleton và test |
| T09 | M1 | Thiết kế, viết và build Button Driver | Contract button tại G2. Build .ko dùng context T06 | Button .ko và CLI |
| T10 | M4 | Thiết kế, viết và build LCD Driver | Contract LCD tại G2. Build .ko dùng context T06 | LCD .ko và CLI |
| T11 | M3 | Finalize overlay và kiểm tra bindings | T02, contract DT tại G2, context T06 để build | DTBO và bằng chứng kiểm tra binding |
| T12 | M1/M2 | Kiểm tra wiring, Button .ko và CLI trên Pi | T02, T07, T09, T11 | Evidence button |
| T13 | M4/M2 | Kiểm tra LCD .ko, màu/geometry và đo transfer | T02, T07, T10, T11 | Evidence LCD. T12 và T13 cùng nghiệm thu G4 |
| T14 | M5 | Menu, monitor, clock/timer và Hardware Test | T08, phần contract liên quan | SDL tests |
| T15 | M5 | Pi backend và cross-build app ARM64 | Contract Pi/backend tại G2, môi trường G1, T14 để build app hoàn chỉnh | ARM64 app và manifest |
| T16 | M2/cả nhóm | Tích hợp thủ công trên Pi | G4, T15 và test SDL T14 | Evidence G5 |
| T17 | M3/M1/M4 | Tích hợp nguồn vào kernel, Kconfig/Kbuild `=y` | G4 | Built-in bundle |
| T18 | M2/cả nhóm | Deploy built-in và regression | T16/T17, quyền deploy | Evidence built-in |
| T19 | M2/M5 | systemd/udev, manual/auto và restart tests | T16, cấu hình service được duyệt | Evidence service cho G6 cùng kết quả T18 |
| T20 | Cả nhóm | Freeze, backup, báo cáo 25–30 trang và diễn tập | G5, ghi rõ kết quả G6 hoặc giới hạn của bản demo module | Evidence G7 |
| T21 | M2/M3 | Network Boot/NFS — DEFERRED | Ngoài lịch, ngoài G0–G7 và P0/P1 | Giữ tham khảo cho tương lai |
| T22 | M4/M5 | Partial update/ABI mới tùy chọn | P0 ổn định và duyệt thay đổi | Đề xuất v2 |
| T23 | M5 | Pomodoro/game tùy chọn | P0 ổn định và còn thời gian | App bổ sung |

## Lịch 14 ngày đề xuất

D1 ưu tiên khảo sát và chuẩn bị lượt Pi. D2–3 dự kiến stock boot, đối chiếu dữ liệu để khóa G1, tiếp tục chuẩn bị schematic và review G2 theo từng interface. D4–5 hướng đến G3 và phát triển theo dependency. D6–7 dành lượt Pi cho hai module độc lập. D8–9 tích hợp MVP. D10–11 thử built-in/systemd và regression. D12 freeze/backup, D13 báo cáo và diễn tập, D14 dự phòng. Lịch phụ thuộc bằng chứng, quyền và lịch Pi. Điều phối M2 theo Q14 PROPOSED. Giữ stock và bản stable gần nhất để recovery, ưu tiên demo module nếu built-in chưa đạt.

## Tiêu chí hoàn thành task

PR ghi lý do, contract bị ảnh hưởng, review của owner, môi trường, lệnh/kết quả thực tế, bằng chứng và rollback khi phù hợp. Q07 benchmark theo [kế hoạch benchmark](../tests/benchmark-plan.md), tại G4/G5 theo khả năng đo. Dùng task ID trong [tiến độ](progress.md) và test ID trong evidence. Tách kết quả host/SDL khỏi kết quả thiết bị. Chỉ ghi PASS khi đã chạy và đạt. Manifest tích hợp tham chiếu commit của các thành phần.

---

<!-- Source: docs/11_TEST_PLAN.md -->

# 11 — Test and acceptance plan (all NOT RUN)

Luồng target: sau khảo sát và xác nhận Pi/USB riêng, chạy stock USB boot T03b trước G1/G2. Dùng kết quả để khóa G1, rồi kiểm self-built kernel, module, tích hợp Pi, built-in và service theo phụ thuộc. Kiểm tra host/desktop và phần cứng ngoại vi có thể đi song song khi đủ điều kiện tương ứng. Hardware photos/terminal logs not yet available. Each test record: test ID, date, tester, board/OS/kernel/toolchain/commit, setup and steps, expected vs observed, status PASS/FAIL/BLOCKED/NOT RUN, artifact link, fault owner and retry. Do not claim simulated results as physical evidence.

| ID | Stage / action | Expected result | Owner |
|---|---|---|---|
| HW01 | Verify exact board and TFT label/pinout/datasheet | model and rails documented | M1/M4 |
| HW02 | Power off continuity/short check, safe rails/GND | no shorts, GPIO signal 3.3V compatible | M1 |
| HW03 | Validate six switches idle/press electrical levels | stable expected levels, no conflicting pin | M1 |
| HW04 | Inspect BL supply/control | current rating safe, no direct heavy GPIO load | M1/M4 |
| BT01 | T03b, cold boot stock OS từ USB riêng trước G1/G2, sau xác nhận T03a | Rootfs đúng USB, aarch64, ghi release/boot mount và kết quả SSH | M2 |
| BT02 | Xác minh media dùng chung trước/sau stock boot | Media dự án khác được giữ nguyên. Nếu cần sửa EEPROM, có xác nhận riêng trước thao tác | M2 |
| BT03 | Deploy self-built bundle, reboot | uname expected release, rootfs/DT/module tree match | M2/M3 |
| BT04 | Restore known-good release in controlled drill | boots after rollback; no data loss | M2 |
| K01 | Cross-build exact commit/config | Image/DTB/modules outputs, recorded compiler/hash | M3 |
| K02 | Reproduce build context on another host | compatible artifacts/build (hash may differ unless reproducible config) | M3 |
| K03 | Check resolved DT and driver binding | correct compatible, GPIO/CS owned once, no spidev conflict | M3 |
| K04 | Verify module arch/vermagic/symbol compatibility | load matching .ko; mismatched rejected without force | M3 |
| B01 | Open button device, read initial idle/held | 1 byte correct, poll initial ready | M1 |
| B02 | Press/release each key | exact bit positions, reserved zero | M1 |
| B03 | Simultaneous UP+SELECT, then all | 0x11, 0x3F, independent release | M1 |
| B04 | Repeated bounce waveform / mechanical test | one stable change per actual accepted transition | M1 |
| B05 | Long hold 2–5s | stable pressed no synthetic repeats from driver | M1 |
| B06 | poll no changes, timeout then button change | sleep/wake, no busy loop or permanent readiness | M1 |
| B07 | Pause reader; press/release repeatedly; resume | latest snapshot, no replay, poll may signal same final state | M1 |
| B08 | Change during read/copy/concurrent workers | coherent bitmask, unseen generation stays pending | M1 |
| B09 | Read 0/1 byte, kích thước sai và copy lỗi | Return 0 cho count 0, snapshot cho count 1, EINVAL với count khác. EFAULT không ack | M1 |
| B10 | Second open, removal/close, unload/reload | documented EBUSY/offline; no hang/UAF; only safe controlled unbind | M1 |
| L01 | LCD driver probe and /dev node | correct binding, init logs, no conflict | M4 |
| L02 | Fill red/green/blue/white/black | actual colors correct (photo/visual) | M4 |
| L03 | Corners, checkerboard, quadrant labels | row-major, orientation/offset correct | M4 |
| L04 | Write frame đúng kích thước, kích thước dương sai, copy lỗi | Trả đủ số byte frame hợp lệ. Wrong size trả `EINVAL`, copy lỗi trả `EFAULT`. Hai trường hợp lỗi không phát SPI | M4 |
| L04 (zero-length) | Trên fd LCD đã mở hợp lệ, gọi `write(fd, buffer, 0)` giữa hai giao dịch frame đã hoàn tất | Trả đúng `0`. Khoảng gọi không có SPI transfer cho LCD, kể cả command. Ghi return value và kiểm bằng SPI trace/instrumentation hoặc logic analyzer | M4 |
| L05 | Multiple frames and measured SPI duration | stable output, measured throughput, no overheating | M4 |
| L06 | SPI error handling and second writer | Trả lỗi SPI phù hợp, không trả thành công một phần. Retry toàn frame khi an toàn. Open khác trả EBUSY | M4 |
| L07 | Stop/unload/reload, controlled offline | no leak/UAF; safe screen/backlight state | M4 |
| A01 | Native SDL on Windows/Linux | window appears with expected logical geometry | M5 |
| A02 | keyboard 6 keys, combinations/focus loss | same bitmask, no stuck key | M5 |
| A03 | graphics known colors/clipping/corners/font | correct pixels; no buffer overflow | M5 |
| A04 | menu navigate/return | consistent screen state | M5 |
| A05 | Test keyboard repeat, stall và đổi màn hình | Chỉ bốn phím hướng repeat, hold 500 ms và interval 33 ms ban đầu, SELECT/RETURN không repeat, release gating và không catch-up | M5 |
| A06 | simulated slow present/reader stall + spam | no action backlog; release gating if held | M5 |
| A07 | System monitor values and invalid input | true Linux Pi values, desktop mock labeled; N/A on failure | M5 |
| A08 | clock and time change | wall time shown; stopwatch/countdown unaffected by wall clock jump | M5 |
| A09 | start/pause/resume/reset countdown/stopwatch | elapsed monotonic correct, no underflow, visual completion | M5 |
| A10 | sustained input while timer active | timers still progress, no starvation | M5 |
| A11 | Hardware Test gồm nhấn và giữ RETURN | Nhấn RETURN hiển thị bit, giữ liên tục 2 giây mới thoát, LCD pattern và trạng thái đúng | M5 |
| A12 | missing device/permissions/failed present | clean error/log, bounded retry, no spin | M5 |
| I01 | ARM64 app manual against two .ko | end-to-end button → UI → LCD | M2/all |
| I02 | run for prolonged period (e.g. 30min proposed) | stable, no accumulating memory/CPU issues | all |
| I03 | full frame while input changes | responsive per measured latency; no replay | all |
| I04 | custom drivers built-in (=y), reboot | devices present without loading project .ko; matching config evidence | M2/M3 |
| I05 | repeat B/L/A core cases on built-in | same UAPI and real functionality | all |
| I06 | systemd cold boot, readiness, stop và restart | Device dependency + bounded retry, Restart=on-failure, delay/rate-limit, một instance, dừng service trước manual | M2/M5 |
| I07 | Quyền device với user non-root | udev 0660, group elt, truy cập theo quyền, sudo chỉ quản trị | M2 |
| I08 | unplug/power loss scenarios only safely | documented recovery; avoid deliberate unsafe disconnect/write corruption | M2 |

Q15 Network Boot/NFS là DEFERRED và không nằm trong test gate. Tham khảo [benchmark Q07](../tests/benchmark-plan.md) cho số liệu CPU/RAM/storage, SPI, FPS, latency, nhiệt và điện năng.

## L04

Chạy ca zero-length trên fd LCD đã mở hợp lệ, khi không có frame hay SPI background cho LCD. Ghi riêng return value và bằng chứng không có command/pixel transfer trong khoảng gọi, sau đó thử lại một frame hợp lệ. Ca này được kiểm ở G4 và chạy lại trong regression built-in ở G6.

## Demo acceptance

Boot own USB into custom ARM64 kernel; show uname, modules/probe logs and /dev nodes; demonstrate CLI tests (stop app to avoid exclusive open), then app with 6 physical keys, menu/monitor/clock/timer/hardware test. Show LCD color/corner pattern and bitmask combination. If built-in achieved, show kernel config =y, no project .ko loaded, device functionality after reboot. If only module, honestly report achieved requirement level and blocker. Show SDL parallel development and source architecture. Explain why IRQ + state/notify, why SPI framework, why ARM64. Capture evidence, not fabricated screenshots. Report measured values with conditions (SPI clock, frame size, kernel, board, method), not theoretical numbers called benchmark.

---

<!-- Source: docs/12_VIVA_REPORT.md -->

# 12 — Viva, learning map and report

Goal: each member can trace own feature from external API to actual source files, register/bit and electrical behavior. Do not need reimplement every framework. Verify exact symbols/files against pinned kernel, avoid claiming implementation details not inspected. References include teacher summaries 2.1–2.5 and official docs.

| Topic | Expected explanation | Evidence to prepare |
|---|---|---|
| Boot chain | ROM vs EEPROM vs firmware; BOOT_ORDER; FAT/ext4; config.txt/cmdline; DT; ARM64 image; kernel mounts root; PID1 | boot diagram, boot files, findmnt/uname |
| USB vs network boot | DHCP/TFTP boot stage vs NFS runtime filesystem, combinations, server availability | sơ đồ tham khảo, Q15 DEFERRED |
| ARM64 | ABI pointer/long, register width vs peripheral regs, support and ecosystem sources; not claim magic SPI speed | ADR-02, official support docs |
| Cross compiler | host/target, native vs cross, WSL2 not ARM, ELF arch and target libs | compiler version, file output, manifest |
| Kconfig/Kbuild/DTC/CMake | config n/m/y, make rules, DT data binary not code, CMake app generator | .config/Kbuild tree, DTS and DTB |
| Kernel module vs built-in | module init/exit, dynamic load/probe, =y kernel link, dependencies, vermagic/symvers, user/kernel | lsmod/modinfo/dmesg/config |
| Char device | major/minor dev_t, cdev, class/device, udev/devtmpfs, fd, fops dispatch, read/write/poll, user copy | trace syscalls and source |
| DT matching | compatible→platform/spi driver; GPIO phandle/flags; reg CS; resource ownership | resolved DT, probe logs |
| GPIO electrical | pull-up active-low, BCM vs header pin, switch bounce, GPIO 3.3V, logical inversion | wiring photo, signal diagram |
| GPIO registers | GPFSEL pin function (3 bits/pin), GPLEV bit, GPSET/GPCLR, edge enable/event detect and clear semantics, pull-up BCM2711 | datasheet offsets/bit examples, pinned controller source |
| MMIO | bus physical vs CPU physical vs virtual, ioremap/readl/writel, barriers, ownership, volatile not lock | diagram and code path in existing controller, don't poke live owned regs |
| IRQ | GPIO edge detection→irqchip→interrupt controller→exception/kernel dispatch→ISR, context restrictions, deferred work | IRQ path and latency reasoning |
| Debounce | raw waveform multiple edges, reschedule delayed work, stable state, both edges, no busy wait | B04 evidence, explain 20 ms mặc định và lý do nếu tinh chỉnh |
| State + notify | snapshot u8, per-open generation, wait queue, poll readiness, read copy and ack, coalescing vs FIFO | B06/B07 tests, explain race |
| Hold/repeat | no additional IRQ on held level; app monotonic deadlines, screen-specific policy, no stale backlog | stopwatch/menu demo |
| SPI | hardware vs bit-bang; controller registers and clock divider, FIFO, CPOL/CPHA, CS, DC/RST; framework and controller source; IRQ/DMA conditional | schematic + logic capture if available |
| ST7789 | reset/init, sleep out, COLMOD, MADCTL, CASET/RASET/RAMWR, GRAM, scan, RGB565 and wire endian | frame examples + physical color/corner tests |
| Throughput | 1,228,800 bits/frame, 32MHz example 38.4ms ideal, actual transfer overhead | measured ms/frame; note full frame vs partial |
| Application | user/kernel separation, portable core, two backends, event loop, no direct MMIO | SDL and Pi demo, interface document |
| Metrics/time | proc/sys sources, deltas, CLOCK_MONOTONIC vs REALTIME, Pi4 no battery RTC | system monitor and timer test |
| Concurrency | IRQ/process contexts, lock vs mutex, no user copy under spinlock, removal/open fd lifetime | source review and error tests |

## Source trace assignment

M1 trace `drivers/pinctrl/bcm/` actual GPIO/pinctrl controller (file/version verify), gpiolib and IRQ subsystem, `drivers/input/keyboard/gpio_keys.c` as educational debounce reference (not substitute for custom driver). M4 trace `drivers/spi/spi-bcm2835.c` if DT selects that controller and SPI core in `drivers/spi/`, datasheet. M3 trace kernel build and OF matching and source config. M2 trace firmware docs + systemd and deployment. M5 trace Linux syscalls/VFS and C backend/SDL. Cite exact commit/file/function/lines in final report; source path suggestions not proof. Use data sheet diagrams to explain bit fields, e.g. BCM17 GPFSEL1 shift=7×3=21, GPLEV0 bit17; verify actual register mapping and interrupt flow from chosen source. Do not claim GIC or DMA path always used unless verified.

## Report outline (25–30 pages; proposed 28 incl required contribution page depending teacher template)

1. Cover; contribution page immediately after cover (each real member name, task IDs, evidence, actual work). 2. Introduction/problem/requirements. 3. Architecture and selected ADR reasons. 4. Hardware schematic/BOM/pinout/power. 5. Boot and custom kernel build. 6. Device Tree and build reproducibility. 7. Button driver design, IRQ, debounce/state and UAPI. 8. LCD driver, SPI/RGB565 and UAPI. 9. App backend/graphics/features. 10. Integration, module→built-in, service. 11. Test method/results/limitations. 12. Conclusion/future work, references. Adjust allocation to teacher template, aim 25–30 pages, English if English class. Report real evidence not invented results. P2.1–2.5 differences explained (ARM32/SD/MMIO example vs ARM64/USB/framework). Explicit limitations: no guarantee every short tap, synchronous SPI, actual performance, missing optional features. Include code excerpts only after implementation and relevant to explanation, avoid dumping full kernel.

Demo script: intro requirement and rationale; hardware boot; terminal uname/config/driver nodes; CLI test independent; system monitor, clock and timer, button test and LCD patterns; show SDL mock and architecture; show built-in if achieved; Q&A. Ensure backup bootable USB release, manual launch, stop auto service for CLI tests. Do not present a fake test or pretend no issues.

---

<!-- Source: docs/13_TBD_RISKS.md -->

# 13 — Quyết định Q01–Q15, TBD và rủi ro

**LOCKED** là lựa chọn đã chốt. **PROPOSED** là phương án dự kiến. **TBD** là dữ liệu hoặc quyết định còn thiếu. **DEFERRED** là hạng mục tạm hoãn khỏi phạm vi hiện tại. **NOT RUN** là chưa kiểm thử. Mỗi dòng có thể có cả phần LOCKED và TBD. [Tiến độ](progress.md) · [Gate và task](phase0/10_TASKS_GATES.md)

| ID | Quyết định hiện hành | TBD, owner và mốc |
|---|---|---|
| Q01 | **LOCKED** Ưu tiên hai custom character drivers dùng GPIO descriptor, GPIO IRQ và SPI Framework. Tái sử dụng controller Linux. Nhóm tự viết UAPI, IRQ/debounce, init ST7789 và truyền frame, đồng thời trace đến controller/thanh ghi/bit. Nếu giảng viên yêu cầu raw MMIO, trình phương án kiến trúc trước khi triển khai. Hướng kết hợp chỉ xem xét nếu giảng viên chấp nhận | **TBD** Giảng viên chấp nhận framework hoặc phương án kết hợp. M1/M4 phối hợp cả nhóm trước phần driver tại G2 |
| Q02 | **LOCKED** USB boot chính, Raspberry Pi Imager, SSH qua LAN hoặc Wi-Fi. Giữ EEPROM hiện trạng nếu USB boot hoạt động | **TBD** Model/revision, RAM, EEPROM version, BOOT_ORDER, USB mass storage support, adapter, model/dung lượng/tình trạng USB, quyền Pi/USB và quyền EEPROM riêng nếu cần. M2 khảo sát T03a, ghi log T03b, bàn giao M3 trước G1 |
| Q03 | **LOCKED** Raspberry Pi OS Lite ARM64 Stable chính thức, giữ cơ chế initramfs mặc định. Giữ image đã khóa trong phát triển | **TBD** Release image, SHA256, stock kernel, phân vùng/mount path thực tế và initramfs tương thích custom kernel. M2/M3 thu ở T04a/T03b, khóa G1 và xác minh custom boot tại G3 |
| Q04 | **LOCKED** Raspberry Pi Linux, `bcm2711_defconfig` làm nền, so stock config rồi điều chỉnh khi cần. GCC `aarch64-linux-gnu-`, cross chính, native Pi dự phòng, WSL2 và Linux native, build scripts chung | **TBD** Commit/config/hash, toolchain, KERNELRELEASE và context tái lập. M3 khóa đầu vào G1, T06 cung cấp output/context trước build module, T07/G3 kiểm trên target |
| Q05 | **LOCKED** Landscape là hướng thiết kế. Backlight luôn bật trong P0 nếu module/mạch cấp nguồn cho phép. PWM ngoài phạm vi bắt buộc. **PROPOSED** 320×240 | **TBD** Datasheet/model, độ phân giải, VCC/mức logic/BL, pinout/CS/DC/RST, RGB/BGR, rotation/offset, init và timing. M1/M4 xác minh trước đấu nối và khóa geometry tại G2, kiểm chứng panel G4 |
| Q06 | **LOCKED** Sáu tactile switch độc lập, active-low nối GND, ưu tiên pull-up nội, 1 = pressed. Dự trù GPIO nút và tín hiệu LCD theo module, VCC/GND, I²C tương lai. LCD chỉ ghi không yêu cầu MISO | **TBD** BCM/header, đặc tính switch/pull-up và GPIO ownership. M1 xác minh wiring, M3 review pinctrl/DT, G2 chốt pinout |
| Q07 | **LOCKED** Hardware SPI. **PROPOSED** SPI0/CE0 nếu phù hợp, bắt đầu từ clock thấp hợp lệ theo datasheet rồi tăng sau khi kiểm chứng. Phương pháp phụ thuộc Q01 | **TBD** Controller/CS/mode, timing, clock tối đa và clock đo được. M3/M4 chốt binding tại G2, đo G4/G5 cùng M1/M2/M5 theo [benchmark](../tests/benchmark-plan.md) |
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

---

<!-- Source: docs/14_REFERENCES.md -->

# 14 — References and mapping to course

## User-provided course sources (included verbatim in references/)

- [Final Project Description HK1-26-27.pdf](references/Final%20Project%20Description%20HK1-26-27.pdf): official assignment, choice 2 and final report; read original PDF text. Course PDF is authority for grading. Course video summaries below are user-provided Markdown summaries, not original verified video recordings.
- [2.1.md](references/2.1.md): P2.1 local kernel build Pi4, ARM32 zImage, modules/DTBs, boot config and uname. Adapt architecture/USB paths.
- [2.2.md](references/2.2.md): P2.2 Ubuntu host cross compile, ARM32 toolchain, FAT32/ext4 SD staging, INSTALL_MOD_PATH, deployment. Adapt ARM64 and USB.
- [2.3.md](references/2.3.md): P2.3 procfs module, module_init/exit, proc_create, proc_ops vs old fops, user copies, insmod/rmmod/dmesg. Learning precursor; project uses char devices, not procfs replacement.
- [2.4.md](references/2.4.md): P2.4 char device, major/minor, cdev/class/device, fops, C/Python testing, class_create version variation. Apply modern matching API and robust lifetime.
- [2.5.md](references/2.5.md): P2.5 direct MMIO GPIO LED example, BCM2711 address and registers, ioremap, raw volatile pointer. Study to bit level; project uses GPIO descriptor/SPI framework, avoid competing MMIO and hardcoded GPIO0. Ask teacher acceptance.
- [FIGMA_GUIDELINES.md](references/FIGMA_GUIDELINES.md): official board and palette, repository tree conventions. Old architecture example ARM32 not binding.

## Official technical references checked for this handoff (2026-12-12)

| Source | Use / finding |
|---|---|
| [Raspberry Pi Linux kernel](https://www.raspberrypi.com/documentation/computers/linux_kernel.html) | Pi4 ARM64 bcm2711_defconfig, Image, cross-toolchain; Pi kernel build support for BCM2711 ARM32 removed from 6.18 |
| [Pi computer hardware / EEPROM](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html) | USB boot/BOOT_ORDER, boot flow and recovery |
| [Pi configuration](https://www.raspberrypi.com/documentation/computers/configuration.html) | overlays resolved by firmware, kernel8 naming |
| [config.txt](https://www.raspberrypi.com/documentation/computers/config_txt.html) | boot options, check actual OS paths |
| [Pi remote access](https://www.raspberrypi.com/documentation/computers/remote-access.html) | SSH and network boot/NFS setup |
| [Pi getting started](https://www.raspberrypi.com/documentation/computers/getting-started.html) | Imager/boot media |
| [Pi OS](https://www.raspberrypi.com/documentation/computers/os.html) | 64-bit and 32-bit OS distinction |
| [Linux GPIO descriptor consumer](https://docs.kernel.org/driver-api/gpio/consumer.html) | GPIO logical values, can-sleep access, gpiod_to_irq |
| [Linux GPIO driver API](https://docs.kernel.org/driver-api/gpio/driver.html) | gpiochip/irqchip relationships |
| [Linux SPI API](https://docs.kernel.org/driver-api/spi.html) | spi_device/controller, messages/transfers, synchronization and transfer constraints |
| [Linux external modules](https://docs.kernel.org/kbuild/modules.html) | exact Kbuild context and Module.symvers requirements |
| [Raspberry Pi OS 64-bit announcement](https://www.raspberrypi.com/news/raspberry-pi-os-64-bit/) | explicit compatibility rationale |
| [PyTorch release matrix](https://github.com/pytorch/pytorch/blob/main/RELEASE.md) | Linux aarch64/x86_64 wheel platforms |
| [TensorFlow pip installation](https://www.tensorflow.org/install/pip) | Linux AArch64 CPU packages maintained by AWS |
| [Node.js supported platforms](https://github.com/nodejs/node/blob/main/BUILDING.md#supported-platforms) | Linux arm64 Tier1, armv7 Experimental from v24 |
| [Rust platform support](https://doc.rust-lang.org/rustc/platform-support.html) | aarch64 GNU Linux Tier1, armv7 hardfloat Tier2 |

## Additional reference starting points (verify selected revision before implementation)

- BCM2711 ARM peripherals datasheet: https://datasheets.raspberrypi.com/bcm2711/bcm2711-peripherals.pdf — register/physical/bus mapping; not exact module pinout.
- ST7789 variant datasheet example: https://dl.espressif.com/dl/schematics/LCD_ST7789.pdf — verify actual module and controller revision first.
- Pi Linux source: https://github.com/raspberrypi/linux — pin commit. GPIO/IRQ/SPI/controller files depend on chosen kernel. Linux docs: https://docs.kernel.org/ ; DT spec: https://www.devicetree.org/specifications/ ; SDL2 docs: https://wiki.libsdl.org/SDL2/FrontPage ; CMake: https://cmake.org/cmake/help/latest/ ; systemd: https://www.freedesktop.org/software/systemd/man/ .
- Earlier discussed Ollama Linux ARM64 distribution and GitHub Actions native arm64 runners: https://github.com/ollama/ollama/blob/main/docs/linux.mdx ; https://github.blog/changelog/2025-08-07-arm64-hosted-runners-for-public-repositories-are-now-generally-available/ . These are illustrative ecosystem references, not dependencies or verified Pi performance benchmarks.

Reference links are living documentation; check applicability during T04a and use the pinned source revision selected at G1. Do not equate official Pi kernel build policy with removal of all upstream ARM32 support.

---

<!-- Source: docs/15_DIAGRAMS.md -->

# 15 — Mermaid architecture diagrams

12 sơ đồ nguồn `.mmd` trong `../diagrams/`. Có thể paste nguyên file vào https://mermaid.live hoặc trình preview Mermaid. Màu viền vàng = tự làm/tự build, aqua = tùy chỉnh, xám = stock; các sơ đồ sequence/gate dùng mặc định. Các mũi tên có thể biểu thị call, data hoặc dependency như nhãn; không phải sơ đồ dây điện. Đây là conceptual model, chưa xác nhận trên phần cứng. Tầng 4 thuộc kernel space, Boot là startup path. Khi khác với FigJam overview, dùng contract hiện hành ở [08_INTERFACE_CONTRACTS](phase0/08_INTERFACE_CONTRACTS.md). Các sơ đồ thể hiện dependency sau revision quyết định Q01–Q15. Kết quả kiểm tra sơ đồ là kiểm tra tài liệu. Bằng chứng stock boot và hardware vẫn được theo dõi riêng.

## Kiến trúc tổng thể 5 tầng
[Nguồn 01_system.mmd](diagrams/01_system.mmd)

```mermaid
flowchart LR
  subgraph Host["HOST x86-64 — Windows/WSL2 hoặc Xubuntu"]
    direction TB
    GIT["Git / GitHub<br/>Feature branch + PR"]
    KB["Cross build kernel/drivers<br/>ARCH=arm64; Kbuild + Make + DTC"]
    AB["CMake app<br/>cross ARM64 / native desktop"]
    PACK["Release manifest<br/>Image + DTB + DTBO + modules + app"]
    DB["Desktop backend<br/>SDL2; simulated metrics"]
    SDL["SDL2 desktop<br/>window + keyboard"]
    GIT --> KB --> PACK
    GIT --> AB --> PACK
    AB --> DB
  end
  subgraph B["T2 — Boot / deployment (luồng startup riêng)"]
    direction TB
    ROM["Boot ROM (SoC)"] --> EEPROM["EEPROM<br/>BOOT_ORDER USB"]
    EEPROM --> FAT["USB FAT32<br/>firmware + config + cmdline"]
    FAT --> IMG["ARM64 kernel Image + resolved DTB"]
    ROOT["USB ext4 rootfs<br/>OS Lite + libs + modules"]
    PID["systemd / udev<br/>non-root elt, 0660, manual"]
    NET["DEFERRED: Network Boot/NFS<br/>tham khảo tương lai"]
    EEPROM -. Q15 DEFERRED .-> NET
    NET -. boot files .-> IMG
  end
  subgraph PI["Raspberry Pi 4 — runtime"]
    direction TB
    subgraph A["T5 — User space / Application C"]
      direction TB
      EV["Event loop + Input policy<br/>hold 500 ms; repeat 33 ms ban đầu; release gating"]
      UI["Menu / System Monitor<br/>Clock & Timer / Hardware Test"]
      GR["Graphics library tự viết<br/>canonical RGB565 framebuffer"]
      API["Common Hardware Abstraction API"]
      PB["Pi backend<br/>fd / poll/read/write; metrics"]
      EV -->|actions| UI -->|draw calls| GR -->|frame| API
      API --> PB
      PB -->|state/time/status| EV
    end
    subgraph K["T3 — Linux kernel space"]
      direction TB
      VFS["System calls / VFS / cdev<br/>fd → fops; copy_to/from_user"]
      DT["Device Tree / OF match<br/>2 overlays: elt,buttons / elt,st7789"]
      MET["/proc, /sys, statvfs, uname, clocks"]
      subgraph D["T4 — Custom device drivers (inside kernel)"]
        direction LR
        BD["Button Driver<br/>IRQ + debounce; stable u8<br/>generation + wait queue"]
        LD["ST7789 Driver<br/>init + window + RGB565<br/>sync write/chunk"]
      end
      GPIO["gpiolib / pinctrl / IRQ core<br/>controller driver; MMIO"]
      SPI["SPI core + controller driver<br/>messages/transfers; MMIO"]
      VFS <-->|read/poll| BD
      VFS -->|write| LD
      DT -->|probe and properties| BD
      DT -->|probe and properties| LD
      BD <-->|GPIO descriptors and IRQ| GPIO
      LD -->|DC/RST| GPIO
      LD -->|SPI messages| SPI
    end
    subgraph H["T1 — Hardware"]
      direction LR
      BTN["6 buttons<br/>active-low, switch nối GND, ưu tiên pull-up nội"]
      SOCG["BCM2711 GPIO + IRQ controller"]
      CPU["Cortex-A72 + RAM<br/>interconnect"]
      SOCS["BCM2711 SPI controller<br/>FIFO/clock/shift"]
      TFT["ST7789 TFT 2.8in<br/>GRAM → panel"]
      USB["USB 64 GB + Ethernet optional"]
      PWR["5V power + common GND"]
      BTN -->|electrical edges| SOCG -->|interrupt| CPU
      CPU -->|register writes| SOCS -->|MOSI/SCLK/CS| TFT
      SOCG -->|DC/RST| TFT
    end
    PB <-->|syscall / byte count / readiness| VFS
    MET -->|metrics and time| PB
    GPIO <-->|MMIO / IRQ| SOCG
    SPI -->|MMIO| SOCS
  end
  PACK -->|SCP / install / reboot| FAT
  PACK -->|modules and app| ROOT
  USB -->|boot and filesystem media| FAT
  USB --> ROOT
  IMG -->|kernel entry| K
  IMG -->|DTB| DT
  K -->|mount rootfs| ROOT --> PID
  PID -->|exec after device readiness| EV
  NET -. NFS client if configured .-> ROOT
  API -. build alternative .-> DB
  DB -. state/time/status .-> EV
  DB <-->|SDL2 calls / keyboard events| SDL
  PWR -. power .-> CPU
  PWR -. verified supply .-> TFT
  classDef own fill:#302b19,stroke:#FACC15,color:#fff,stroke-width:2px
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff,stroke-width:2px
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class BD,LD,EV,UI,GR,API,PB,DB,IMG,PACK own
  class EEPROM,FAT,DT,NET,KB,AB,PID,GIT cfg
  class ROM,ROOT,VFS,MET,GPIO,SPI,BTN,SOCG,CPU,SOCS,TFT,USB,PWR,SDL stock
```

## Boot / rootfs / systemd
[Nguồn 02_boot.mmd](diagrams/02_boot.mmd)

```mermaid
flowchart TD
  P["Power ON"] --> R["Boot ROM trong BCM2711"] --> E["EEPROM bootloader"]
  E --> O{"BOOT_ORDER / boot media"}
  PRE["T03a: quyền dùng Pi + USB riêng đã xác nhận"] -. điều kiện T03b .-> U
  O -->|USB| U["USB FAT32 boot partition"]
  O -. Q15 DEFERRED, tham khảo .-> DHCP["DHCP address / boot metadata"] --> TFTP["TFTP boot files"]
  U --> F["Firmware start4.elf/fixup4.dat<br/>config.txt + cmdline.txt"]
  TFTP --> F
  F --> DT["Base DTB + overlay nếu cấu hình<br/>firmware resolves tree"]
  F --> I["ARM64 kernel8.img / explicit custom Image<br/>giữ initramfs mặc định OS"]
  DT --> K["Kernel entry, memory, buses, driver init"]
  I --> K
  K --> RT{"root= / root mount path"}
  RT -->|P0 ext4| EXT["USB root filesystem /"]
  RT -. optional NFS .-> NFS["Host exports separate ARM64 Pi rootfs<br/>NFS client in kernel"]
  EXT --> PID["PID 1 systemd"]
  NFS --> PID
  K --> DR["Built-in drivers probe<br/>or modules loaded later"]
  EXT --> MOD["/lib/modules/kernel-release"] --> DR
  DR --> DEV["cdev / devtmpfs / udev<br/>device ready, group elt, 0660"]
  PID -->|T03b stock trước G1/G2| OBS["Ghi OS, kernel, root mount và SSH"]
  OBS --> G1["Dữ liệu cho T04b / G1"]
  PID -->|hệ thống tích hợp| SVC["device dependency + bounded retry<br/>Restart=on-failure / manual"]
  DEV --> SVC --> APP["App running in user space"]
  K -. failure .-> REC["Restore known-good matched bundle<br/>backup config/Image/DTB/modules"]
  REC --> E
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class I,DR,APP own
  class E,O,DT,F,SVC,REC,DHCP,TFTP,NFS cfg
  class P,R,U,K,RT,EXT,MOD,PID,DEV stock
```

## GPIO IRQ và debounce
[Nguồn 03_button_irq.mmd](diagrams/03_button_irq.mmd)

```mermaid
flowchart TD
  subgraph PH["T1 — electrical"]
    SW["Switch closes/opens<br/>3.3V pull-up active-low"] --> PIN["GPIO input level<br/>GPLEV bank bit"]
    PIN --> DET["GPIO edge detection<br/>rising/falling enable + event status"]
    DET --> IC["IRQ controller / CPU exception"]
  end
  subgraph K["T3/T4 — Kernel space"]
    IC --> CORE["GPIO irqchip + generic IRQ dispatch"]
    CORE --> ISR["Registered IRQ handler<br/>minimal, no sleep"]
    ISR --> SCHED["Restart per-button delayed work<br/>debounce deadline (20 ms initial default)"]
    SCHED --> RET["Return from ISR immediately"]
    SCHED --> WORK["Deferred work when deadline due"]
    WORK --> SAMPLE["Read logical descriptor value<br/>validate generation/deadline"]
    SAMPLE --> STALE{"New edge during sample?"}
    STALE -->|yes| SCHED
    STALE -->|no| DIFF{"Stable bit differs?"}
    DIFF -->|no| NONE["No new notification"]
    DIFF -->|yes| UPDATE["Atomic state + generation update<br/>under appropriate lock"]
    UPDATE --> WAKE["Wake wait queue after publish"]
    SNAP["read: snapshot u8 + generation<br/>copy_to_user outside spinlock<br/>ack copied generation on success"]
    POLL["poll_wait + check unseen generation<br/>initial unread or changed = ready"]
    UPDATE --> SNAP
    WAKE --> POLL
    SNAP -->|ack| POLL
  end
  subgraph U["T5 — Application"]
    WAIT["poll(fd, timeout)"] --> POLL
    POLL -->|ready| READ["read(fd,1)"] --> SNAP
    SNAP -->|1-byte state| COMP["Compare old/new, resync if stalled"]
    WAIT -->|timeout| TIMER["monotonic deadlines"]
    COMP --> TIMER --> ACTION["Press/release/hold/repeat policy<br/>no replay of stale actions"]
    ACTION --> UI["Update UI if needed"] --> WAIT
  end
  DT["elt,buttons overlay<br/>six named GPIO properties, pinctrl TBD"] --> CORE
  DT --> SAMPLE
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class ISR,SCHED,WORK,SAMPLE,STALE,DIFF,UPDATE,WAKE,SNAP,POLL,WAIT,READ,COMP,TIMER,ACTION,UI,RET,NONE own
  class DT cfg
  class SW,PIN,DET,IC,CORE stock
```

## Sequence: State + Notification
[Nguồn 04_button_sequence.mmd](diagrams/04_button_sequence.mmd)

```mermaid
sequenceDiagram
  participant U as User / physical UP
  participant H as GPIO + IRQ hardware
  participant D as Button IRQ/debounce driver
  participant W as Wait queue + VFS
  participant A as App event loop
  A->>W: open + initial read (1 byte)
  W-->>A: 0x00, initial generation seen
  A->>W: poll(fd, timeout)
  Note over A,W: App sleeps when no pending generation
  U->>H: Press (falling edge, possible bounce)
  H->>D: IRQ on each edge
  D->>D: Restart deferred work, return ISR immediately
  Note over D: Stable for debounce interval (20 ms initial default)
  D->>D: Sample logical GPIO#59; state=0x01#59; gen++
  D->>W: Publish then wake wait queue
  W-->>A: poll readable
  A->>W: read(fd,1)
  W->>D: Snapshot state + generation
  D-->>A: 0x01#59; acknowledge only copied generation
  A->>A: UP initial action, start monotonic hold deadline
  Note over U,D: Holding button produces no additional stable transition
  A->>W: poll with timeout until next deadline
  W-->>A: timeout
  A->>A: Repeat if allowed and still held#59; no catch-up burst
  U->>H: Release (rising edge)
  H->>D: IRQ + deferred debounce
  D->>W: state=0x00#59; gen++#59; wake
  W-->>A: poll ready
  A->>W: read latest state
  W-->>A: 0x00
  A->>A: Cancel repeat
  rect rgb(40,40,40)
    Note over A,D: If App is blocked during SPI frame write:
    U->>H: Press then release several times
    H->>D: Stable changes update state/gen
    D->>W: Notifications coalesce#59; no FIFO
    A->>W: Resume, read latest snapshot
    W-->>A: 0x00 (possible unseen changes)
    A->>A: No replay#59; if held, apply release gating
  end
```

## LCD pipeline
[Nguồn 05_lcd.mmd](diagrams/05_lcd.mmd)

```mermaid
flowchart TD
  subgraph APP["T5 — App"]
    MOD["UI module state"] --> DRAW["Graphics primitives + bitmap font"]
    DRAW --> BUF["Canonical u16 RGB565 RAM buffer<br/>clip, 320 x 240 proposed"]
    BUF --> SER["Pi backend serialize high byte first<br/>row-major, 153600 bytes if 320 x 240"]
    BUF --> SDL["Desktop backend SDL2 texture<br/>host endian conversion"]
    SER --> SYSC["write(fd, frame, exact size)"]
  end
  subgraph K["T3/T4 — Kernel"]
    SYSC --> VFS["VFS → LCD write handler"]
    VFS --> ZERO{"count = 0?"}
    ZERO -->|yes| NOOP["Return 0, no SPI command or pixel data"]
    ZERO -->|no| VALID{"Online + exact count?"}
    VALID -->|no| ERR["Return negative errno"]
    VALID -->|yes| COPY["Copy complete frame from user<br/>kernel buffer; no SPI on copy failure"]
    COPY --> LOCK["Serialize transfer / mutex"]
    LOCK --> WIN["Set CASET/RASET window<br/>logical orientation and offsets"]
    WIN --> RAMWR["RAMWR command; DC=DATA"]
    RAMWR --> CH["Chunk within max transfer/message<br/>panel CS and continuation rules"]
    CH --> CORE["spi_message / spi_transfer<br/>spi_sync / controller dispatch"]
    CORE --> CTRL["Controller driver<br/>CLK/CS/FIFO; IRQ or DMA if used"]
    CTRL --> CHECK{"All transfers successful?"}
    CHECK -->|yes| DONE["Return exact full frame count"]
    CHECK -->|no| ERR
    DT["elt,st7789 overlay → spi_device match<br/>reg, mode/speed, DC/RST/BL"] --> PROBE["Probe, resource acquire, reset/init<br/>register char dev only after ready"]
    PROBE --> VALID
    WIN --> GP["GPIO descriptors<br/>DC / RST (BL optional)"]
  end
  subgraph HW["T1 — Hardware"]
    CTRL -->|MMIO| REG["SPI peripheral registers + FIFO"]
    REG -->|MOSI/SCLK/CS| LCD["ST7789 command decoder / GRAM"]
    GP -->|electrical DC/RST| LCD
    LCD --> PIX["LCD panel scanning / pixels"]
  end
  DONE -->|return bytes| APP
  NOOP -->|return 0| APP
  ERR -->|log, resync, whole-frame retry if safe| APP
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class MOD,DRAW,BUF,SER,SYSC,ZERO,NOOP,VALID,COPY,LOCK,WIN,RAMWR,CH,CHECK,DONE,ERR,PROBE own
  class DT cfg
  class SDL,VFS,CORE,CTRL,GP,REG,LCD,PIX stock
```

## Event loop và UI
[Nguồn 06_application.mmd](diagrams/06_application.mmd)

```mermaid
flowchart TD
  START["Initialize selected backend / graphics / app"] --> INIT["Read initial state<br/>suppress held keys until release if needed"]
  INIT --> NEXT["Compute next monotonic deadline<br/>refresh, timer, hold/repeat, metrics"]
  NEXT --> WAIT["wait_input(timeout)<br/>Pi poll / SDL wait"]
  WAIT --> EVENT{"Result"}
  EVENT -->|ready| READ["Read current stable snapshot"]
  EVENT -->|timeout| TICK["No new input"]
  EVENT -->|quit/stop| END["Graceful shutdown / close resources"]
  EVENT -->|error| ERR["Log + bounded retry or stop"]
  ERR -->|retry| INIT
  ERR -->|stop| END
  READ --> RESYNC{"Stall / screen transition?"}
  RESYNC -->|yes| DROP["Resync state<br/>discard stale action; block held keys"]
  RESYNC -->|no| DELTA["Compare old/new<br/>update press/release timestamps"]
  DROP --> TIMER["Check monotonic deadlines every loop"]
  DELTA --> TIMER
  TICK --> TIMER
  TIMER --> POLICY["Chỉ hướng repeat<br/>hold 500 ms, interval 33 ms ban đầu"]
  POLICY --> MENU["Menu / navigation"]
  POLICY --> MON["System Monitor"]
  POLICY --> CLK["Clock / Stopwatch / Countdown"]
  POLICY --> TEST["Hardware Test<br/>nhấn RETURN để kiểm, giữ 2 s để thoát"]
  MENU --> DIRTY{"UI dirty?"}
  MON --> DIRTY
  CLK --> DIRTY
  TEST --> DIRTY
  DIRTY -->|no| NEXT
  DIRTY -->|yes| DRAW["Draw latest framebuffer from UI state"] --> PRESENT["present(frame)<br/>Pi synchronous / SDL window"]
  PRESENT -->|success| NEXT
  PRESENT -->|error| ERR
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  class START,INIT,NEXT,WAIT,EVENT,READ,TICK,END,ERR,RESYNC,DROP,DELTA,TIMER,POLICY,MENU,MON,CLK,TEST,DIRTY,DRAW,PRESENT own
```

## Backend abstraction và metrics
[Nguồn 07_backend_metrics.mmd](diagrams/07_backend_metrics.mmd)

```mermaid
flowchart TB
  subgraph C["Common application core — C"]
    UI["Menu / module state"]
    EV["Input policy + event loop"]
    GR["RGB565 graphics"]
    API["Platform API: init / wait / state / present<br/>metrics / time / shutdown"]
    UI --> GR --> API
    API --> EV --> UI
  end
  API -->|build target PI| PI["Pi backend (ARM64 Linux)"]
  API -->|build target DESKTOP| DE["Desktop backend (x86-64)"]
  PI <-->|read/poll 1B| B["/dev/project_buttons"]
  PI -->|write 153600 B| L["/dev/project_lcd"]
  PI <-->|metrics / time| OS["Linux kernel user-facing APIs"]
  OS --> STAT["/proc/stat → CPU deltas"]
  OS --> MEM["/proc/meminfo → MemAvailable"]
  OS --> TEMP["/sys/class/thermal → temp"]
  OS --> FS["statvfs → root storage"]
  OS --> UP["/proc/uptime + uname"]
  OS --> TM["REALTIME wall clock<br/>MONOTONIC durations"]
  DE <-->|keydown/up; focus; quit| KEYS["SDL2 keyboard → logical 6 bits"]
  DE -->|texture/render| WIN["SDL2 virtual TFT window"]
  DE <-->|validity flags / time| MOCK["Host adapter or labeled simulated metrics"]
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class UI,EV,GR,API,PI,DE own
  class B,L,OS,STAT,MEM,TEMP,FS,UP,TM,KEYS,WIN,MOCK stock
```

## Cross build, module → built-in
[Nguồn 08_build_module.mmd](diagrams/08_build_module.mmd)

```mermaid
flowchart TD
  SURVEY["T04a khảo sát + T03b log stock USB boot"] --> G1["T04b / G1 khóa môi trường"]
  G1 --> SRC["Pinned Raspberry Pi Linux commit"] --> CFG["ARCH=arm64<br/>bcm2711_defconfig + reviewed fragment"]
  G1 --> TOOL
  TOOL["Pinned aarch64-linux-gnu toolchain<br/>host Linux or WSL2"] --> KB["Kbuild / GNU Make"]
  CFG -->|.config| KB
  SRC --> BASE["Base board DTS"] --> DTC["DTC via kernel build"] --> DTS["Board DTB"]
  G2["G2 chốt DT và điều kiện driver theo UAPI LOCKED"] --> DT["Custom overlay source"]
  DT --> DTBO["Build DTBO theo binding đã duyệt"]
  DTBO --> TEST
  G2 --> BUTTON
  G2 --> LCD
  KB --> IMG["Image (kernel8.img/custom)"]
  KB --> MOD["modules + release + headers + Module.symvers"]
  IMG --> PKG["Matched boot/deploy manifest"]
  DTS --> PKG
  MOD --> PKG
  PKG --> BOOT["M2 deploy on intended USB<br/>backup then boot verified release"]
  MOD --> CTX["Exact external-module build context"]
  CTX --> BUTTON["Button source + Kbuild"]
  CTX --> LCD["LCD source + Kbuild"]
  BUTTON --> KO["Two matching .ko"]
  LCD --> KO
  BOOT --> TEST["Install/load .ko; probe and CLI test"]
  KO --> TEST
  TEST --> OK{"Both modules pass?"}
  OK -->|no| FIX["Owner fixes module; rebuild/test"] --> CTX
  OK -->|yes| PATCH["In-tree integration<br/>Kconfig + Kbuild =y"]
  PATCH --> B2["Rebuild Image + matching DT/modules"] --> D2["Deploy, reboot, retest built-in"]
  D2 --> PASS{"Built-in verified?"}
  PASS -->|yes| RELEASE["Advanced release + report evidence"]
  PASS -->|no| BACK["Rollback known-good .ko release"]
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  class SRC,TOOL,CFG,KB,DTC,CTX,PKG,BOOT,D2 cfg
  class DT,DTS,IMG,MOD,BUTTON,LCD,KO,TEST,PATCH,B2,RELEASE,FIX,BACK own
```

## Owner và hợp đồng bàn giao
[Nguồn 09_handoffs.mmd](diagrams/09_handoffs.mmd)

```mermaid
flowchart LR
  M1["M1 Hardware + Button driver"]
  M2["M2 Boot + deployment + integration"]
  M3["M3 Kernel + build + DT"]
  M4["M4 ST7789 driver"]
  M5["M5 Application + graphics"]
  SPEC["Validated pinout + electrical + LCD data"]
  ABI["Q09 UAPI LOCKED, G2 xác minh chi tiết<br/>Button u8 / LCD frame / backend"]
  CTX["G1 pin phiên bản, G3 xác minh build context"]
  BUNDLE["Image + DT + matching modules"]
  TESTB["Button .ko + CLI evidence"]
  TESTL["LCD .ko + CLI evidence"]
  APP["SDL desktop + ARM64 app + tests"]
  PI["One shared Pi + USB<br/>M2 điều phối lịch theo Q14 PROPOSED"]
  PR["Git feature branches + PR<br/>review interface changes"]
  REL["Integration release + rollback + report"]
  M1 --> SPEC
  M4 --> SPEC
  SPEC --> M3
  SPEC --> M4
  M1 --> ABI
  M4 --> ABI
  M5 --> ABI
  ABI --> M1
  ABI --> M4
  ABI --> M5
  M3 --> CTX --> M1
  CTX --> M4
  M3 --> BUNDLE --> M2
  M1 --> TESTB --> M2
  M4 --> TESTL --> M2
  M5 --> APP --> M2
  M2 --> STOCK["T03a quyền Pi/USB riêng → T03b stock boot"]
  STOCK -->|OS/boot logs trước G1| M3
  M2 <-->|deploy / logs| PI
  M2 --> REL
  M1 --> PR
  M2 --> PR
  M3 --> PR
  M4 --> PR
  M5 --> PR
  PR --> REL
  REL -. failure: owner fixes .-> M1
  REL -. failure: owner fixes .-> M4
  REL -. failure: owner fixes .-> M5
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  class M1,M2,M3,M4,M5,TESTB,TESTL,APP,REL own
  class SPEC,ABI,CTX,BUNDLE,PR cfg
```

## Dependency và gate
[Nguồn 10_gates.mmd](diagrams/10_gates.mmd)

```mermaid
flowchart TD
  G0["G0 đã duyệt phạm vi và kiến trúc"]
  G0 --> HW["T01/T02 Khảo sát hardware, schematic và pinout"]
  G0 --> PRE["T03a Xác nhận quyền dùng Pi và USB riêng, nhận diện USB, backup"]
  G0 --> ENV["T04a Khảo sát OS, kernel, host và toolchain"]
  G0 --> DESK["T08 Phần desktop độc lập, theo scope được duyệt"]
  PRE --> STOCK["T03b Stock USB boot + log OS, rootfs, SSH"]
  ENV -->|image để thử| STOCK
  ENV --> LOCK["T04b Đối chiếu dữ liệu và khóa manifest"]
  STOCK --> LOCK
  LOCK --> G1["G1 Khóa phiên bản và môi trường"]

  G1 --> CONTRACT["T05 Review UAPI LOCKED, pinout, geometry, DT và backend"]
  HW -->|dữ liệu cho contract liên quan| CONTRACT
  REQ["Q01 Xác nhận của giảng viên cho driver"] -->|phần contract driver| CONTRACT
  CONTRACT --> G2["G2 Duyệt Interface Contract"]
  G1 --> KB["T06 Build kernel baseline và xuất context"]
  KB --> DEPLOY["T07 Boot custom baseline và kiểm tra rollback"]
  STOCK --> DEPLOY
  DEPLOY --> G3["G3 Nền tảng target"]
  G2 --> B["T09 Button Driver"]
  G2 --> L["T10 LCD Driver"]
  G2 --> DT["T11 Overlay"]
  KB -->|context để build| B
  KB -->|context để build| L
  KB -->|context để build| DT
  G2 --> APP["T08/T14 SDL mock và chức năng theo contract"]
  DESK --> APP
  G2 --> PIAPP["T15 Pi backend và app ARM64"]
  G1 --> PIAPP
  APP --> PIAPP
  G3 --> TEST["T12/T13 Test module độc lập"]
  HW --> TEST
  B --> TEST
  L --> TEST
  DT --> TEST
  TEST --> G4{"G4 Hai module đạt?"}
  G4 -->|chưa| FIX["Owner sửa và chạy lại"] --> TEST
  G4 -->|đạt| I["T16 Tích hợp Pi chạy thủ công"]
  PIAPP --> I
  I --> G5{"G5 MVP ổn định?"}
  G5 -->|chưa| BUG["Sửa theo owner và giữ rollback"] --> I
  G4 -->|đạt| BUILTIN["T17 Chuẩn bị built-in"]
  G5 -->|đạt| ADV["T18/T19 Deploy built-in, systemd và regression"]
  BUILTIN --> ADV
  ADV --> G6{"G6 Bản nâng cao đạt?"}
  G6 -->|đạt| FREEZE["T20 / G7 Freeze, report và demo"]
  G6 -->|chưa| FALL["Dùng demo module ổn định và ghi giới hạn"] --> FREEZE
  G5 -. sau khi P0 ổn định .-> EXTRA["T22/T23 Partial update hoặc game tùy chọn"]
```

## Truy vết tới bit/thanh ghi
[Nguồn 11_register_learning.mmd](diagrams/11_register_learning.mmd)

```mermaid
flowchart LR
  subgraph G["GPIO — trace from source/API to bit (learning only)"]
    DT["DT phandle + flags"] --> DESC["gpiod_get / gpiod_get_value"]
    DESC --> GL["gpiolib / gpiochip callbacks"] --> PC["BCM pinctrl/GPIO controller driver"]
    PC --> MM["MMIO mapping / readl / writel"]
    MM --> FSEL["GPFSEL: 3 bits per GPIO<br/>BCM17: GPFSEL1 shift 21"]
    MM --> LEV["GPLEV0: bit17 physical level"]
    MM --> EDGE["GPREN / GPFEN / GPEDS<br/>edge detect / status"]
    LEV --> INV["Active-low logical conversion"] --> STATE["u8 stable mask bit0=UP"]
    EDGE --> IRQ["irqchip → generic IRQ → ISR"] --> WORK["Delayed work debounce"] --> DESC
    STATE --> WAKE["generation / wait queue / poll / read"]
  end
  subgraph S["SPI — trace from app to serial bits"]
    PIX["RGB565 red F800 → F8 00"] --> WR["write + ST7789 command/data"]
    WR --> MSG["spi_message / spi_transfer"] --> SDRV["Controller driver chosen by DT"]
    SDRV --> REG["MMIO: control/status, CLK, FIFO"]
    REG --> SHIFT["Clock divider + shift register<br/>IRQ/DMA as actual source uses"]
    SHIFT --> WIRE["MOSI bits / SCLK / CS"] --> GRAM["ST7789 GRAM → scan pixels"]
    WR --> DC["gpiod for DC/RST"] --> GRAM
  end
  NOTE["Do not write existing controller registers directly.<br/>Verify exact BCM2711 register map and pinned source.<br/>ARM64 does not change peripheral register width."]
  NOTE -.-> MM
  NOTE -.-> REG
```

## Network Boot/NFS — DEFERRED, tham khảo
[Nguồn 12_network_optional.mmd](diagrams/12_network_optional.mmd)

```mermaid
flowchart LR
  subgraph H["Q15 DEFERRED — sơ đồ tham khảo"]
    DHCP["DHCP / dnsmasq<br/>IP + boot info"]
    TFTP["TFTP server<br/>Pi boot files, not laptop boot"]
    NFS["NFS export<br/>separate Pi arm64 rootfs"]
  end
  subgraph P["Raspberry Pi 4"]
    E["EEPROM bootloader"]
    K["Linux kernel in RAM"]
    APP["systemd + application"]
    USB["USB boot files / rootfs"]
    E -->|USB boot P0| USB --> K
    K -->|mount USB root P0| USB
    K --> APP
  end
  E <-->|DHCP boot stage| DHCP
  E <-->|TFTP boot stage| TFTP
  TFTP -->|kernel + DT| K
  K <-->|NFS root runtime if configured| NFS
  NOTE["Q15 DEFERRED, ngoài G0–G7 và P0/P1.<br/>Network Boot và Network FS độc lập.<br/>NFS root requires live server; USB root can be independent.<br/>Do not start DHCP on shared school LAN."]
  NOTE -.-> NFS
```
