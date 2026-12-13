# 00 — Baseline, phạm vi, ADR

## Yêu cầu môn học

Nguồn chính thức: [Final Project Description HK1-26-27.pdf](../references/Final%20Project%20Description%20HK1-26-27.pdf), mục Đánh giá cuối kỳ, lựa chọn 2 (phát triển hệ thống nhúng Linux). Nhóm tối đa 5 SV. Viết driver LCD hoặc LED 7 đoạn, kết hợp button. Driver dạng module và cài đặt là mức độ đáp ứng; biên dịch chung với kernel là mức độ tốt. Viết chương trình test và ứng dụng driver để giao tiếp input/output; tự chọn nội dung demo. Raspberry Pi hoặc kit tương tự. Demo phần cứng, trình bày và vấn đáp, báo cáo 25–30 trang; tiếng Anh với lớp tiếng Anh; trang ngay sau bìa phải ghi rõ đóng góp từng thành viên. Lab C404B tuần 8 và 9 (Thứ 3 cả ngày) cho nhóm mượn kit, tự trang bị lưu trữ và ngoại vi; đối chiếu lịch thật với giảng viên. Không nhầm yêu cầu PCB bắt buộc của lựa chọn AVR với lựa chọn Linux. **Hai tuần là thời hạn kế hoạch nhóm đã nêu, không phải lịch tuyệt đối xác nhận trong PDF.**

## Phê duyệt và phụ thuộc Phase 0

**G0 đã duyệt** phạm vi và kiến trúc cấp cao. Sau khảo sát và xác nhận quyền dùng Pi/USB riêng, stock USB boot cung cấp dữ liệu cho G1 khóa phiên bản và môi trường. G2 tiếp theo dành cho các Interface Contract. Công việc độc lập theo phạm vi và phụ thuộc tương ứng. Quy tắc LCD `write(count = 0)` đã chốt trả 0 và không truyền SPI. Các semantics Q09 được khóa, còn chi tiết triển khai chưa xác định review tại G2. Xem [quyết định Q01–Q15](13_TBD_RISKS.md) để phân biệt LOCKED, PROPOSED, TBD, DEFERRED và NOT RUN. [Gate](10_TASKS_GATES.md) · [Contract](08_INTERFACE_CONTRACTS.md)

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

Ba lý do mạnh: (1) tài liệu kernel Raspberry Pi nói từ 6.18 không hỗ trợ build kernel 32bit BCM2711; ARM64 thuận lợi nâng cấp và bảo trì. Điều này không đồng nghĩa upstream ARM32 hay user space armhf biến mất. (2) PyTorch phân phối Linux aarch64/x86_64; TensorFlow có gói Linux ARM64 CPU do AWS duy trì; ARM32 thường cần bản cũ/build riêng. (3) Node.js xếp Linux arm64 Tier 1, ARMv7 Experimental từ v24; Rust aarch64 GNU Linux Tier 1, ARMv7 hardfloat Tier 2. Đây là ví dụ cụ thể, không khẳng định mọi cộng đồng bỏ ARM32. Pi 4 chưa chắc đủ RAM/CPU cho AI lớn; AI không nằm trong MVP. Nguồn: [14_REFERENCES.md](14_REFERENCES.md).

Nếu đổi architecture: hardware giữ nguyên; boot/rootfs đổi bộ image, ABI; kernel đổi ARCH/toolchain/config/output; module build lại đúng kernel; app rebuild với target libs; desktop không đổi nếu portable. Kernel 64bit có thể chạy user space 32bit nếu có compat + libs; kernel module không dùng chéo. Không dùng mixed ABI cho baseline.

## Phạm vi

P0 bắt buộc: USB boot, self-built kernel ARM64, 2 .ko driver, test độc lập, C app + desktop/Pi backend, menu/monitor/clock/stopwatch/countdown/hardware test, report. P1: built-in hai driver, auto-start systemd (đích đã chốt, ưu tiên sau core), polish, phục hồi ổn định. P2: partial update, Pomodoro, game nếu đủ thời gian. Network Boot/NFS là DEFERRED, ngoài mọi gate và P0/P1. Future: sensor AHT20/BMP280, INMP441, audio, AI. Các thiết bị có sẵn khác không phải yêu cầu tích hợp.

**Gate cho phần driver:** xác nhận với giảng viên về framework GPIO/SPI trước khi duyệt contract driver liên quan và viết driver. Đề viết driver, không chỉ bật overlay stock để dùng driver LCD có sẵn. Hai driver custom phải thực hiện logic thật; dùng framework để điều khiển controller. Không dùng `/dev/spidev` + userspace GPIO làm sản phẩm thay driver kernel. Phản hồi của giảng viên vẫn TBD. Nếu yêu cầu raw MMIO, đánh giá và trình thay đổi ADR trước khi triển khai. Chỉ xem xét phương án kết hợp nếu giảng viên chấp nhận.
