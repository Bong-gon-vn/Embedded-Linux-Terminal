# Embedded Linux Multi-function Terminal

Đồ án nhóm năm thành viên xây dựng terminal trên Raspberry Pi 4 Model B. Hai Linux character driver tự viết nhận trạng thái sáu nút và đưa khung hình đến LCD ST7789 qua hardware SPI. Ứng dụng C17 có menu, System Monitor, đồng hồ, stopwatch, countdown và Hardware Test. Mục tiêu môn học gồm kiểm thử riêng từng driver dạng module và tích hợp cùng kernel ở mức nâng cao. [Yêu cầu môn học](docs/references/Final%20Project%20Description%20HK1-26-27.pdf)

**G0 đã duyệt** phạm vi và kiến trúc cấp cao. Tiếp theo là khảo sát, xác nhận quyền dùng Pi và USB riêng, rồi thử stock USB boot trước khi khóa phiên bản tại G1 và duyệt contract tại G2. Stock boot, build và kiểm thử Pi đều chưa chạy. [Tiến độ và gate](docs/progress.md)

## Kiến trúc

Raspberry Pi OS Lite 64-bit chạy trên Pi 4 ARM64, ưu tiên USB boot. Kernel dùng Device Tree Overlay để gắn driver nút và LCD với phần cứng. Ứng dụng có core C và graphics dùng chung, backend Pi dùng device node, backend desktop dùng SDL2 để chạy UI và mô phỏng input. Nhóm kiểm thử module trước, sau đó tích hợp built-in và cấu hình systemd cùng chế độ chạy thủ công. [Kiến trúc](docs/architecture.md)

## Cấu trúc repository

| Thư mục | Nội dung |
|---|---|
| `hardware/` | Schematic, BOM, pinout và datasheet |
| `boot/` | Boot, SSH, deployment, recovery, tham khảo Network Boot/NFS đã DEFERRED |
| `kernel/` | Phiên bản, config, patch, overlays và công cụ build |
| `drivers/` | Button và ST7789, Kconfig/Kbuild |
| `application/` | Core, graphics, apps và backend Pi/desktop |
| `interfaces/` | Giao ước button, display và hardware/DT |
| `tests/` | Kiểm thử phần cứng, driver và tích hợp |
| `docs/` | Baseline, handoff, Mermaid, tài liệu tham khảo và báo cáo |

[Cây thư mục](tree.txt)

## Phân công

| Vai trò | Phụ trách |
|---|---|
| M1 | Hardware, schematic, pinout, Button Driver và test độc lập |
| M2 | USB boot, SSH, deployment, rollback, systemd và tích hợp |
| M3 | Phiên bản kernel, cross-build, Device Tree và build context |
| M4 | ST7789, đặc tính panel, LCD Driver và test độc lập |
| M5 | Ứng dụng C, graphics, SDL2 desktop và Pi backend |

Tên thành viên và lịch sử dụng Pi còn TBD. [Phân công và quy trình Git](docs/phase0/09_TEAM_REPO_TOOLS.md)

## Môi trường phát triển

- Kernel/driver dùng Linux Native hoặc Ubuntu WSL2, Make/Kbuild và GCC `aarch64-linux-gnu-` với build scripts chung. M2 ưu tiên Linux Native cho deployment. Cross-build là luồng chính. Phiên bản cụ thể và sysroot chốt tại G1. [Kernel và build context](kernel/kernel-version.md)
- App dùng C17, CMake + Ninja, build/cache riêng cho từng compiler và target. Desktop dùng SDL2 qua package manager, Windows dùng MSYS2 UCRT64 GCC, Linux dùng native GCC. Pi backend dùng character devices và sysroot khớp OS Stable đã khóa. [Thiết kế ứng dụng](docs/phase0/07_APPLICATION.md)

## Đọc tài liệu

Xem [bảng quyết định Q01–Q15](docs/phase0/13_TBD_RISKS.md), [checklist khảo sát](docs/hardware-survey.md) và [kế hoạch benchmark](tests/benchmark-plan.md).

1. Đọc [mục lục Phase 0](docs/phase0/README.md), [baseline và ADR](docs/phase0/00_BASELINE.md), rồi [kiến trúc và sơ đồ](docs/architecture.md).
2. Đọc [Interface Contract v1 (UAPI LOCKED, chi tiết G2 TBD)](docs/phase0/08_INTERFACE_CONTRACTS.md) cùng các trang [button](interfaces/buttons.md), [display](interfaces/display.md) và [hardware](interfaces/hardware.md).
3. Đối chiếu [tiến độ](docs/progress.md), [kế hoạch gate](docs/phase0/10_TASKS_GATES.md) và [test plan](docs/phase0/11_TEST_PLAN.md). Đọc [AGENTS.md](AGENTS.md) và [AI handoff](docs/AI_HANDOFF.md) trước khi giao việc cho AI.
4. Xem [FigJam chính thức](https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled) và [Architecture Atlas, node 87:1449](https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled?node-id=87-1449). Các sơ đồ cũ có thể chứa lựa chọn lịch sử. Dùng ADR trong baseline v1.0 khi đối chiếu.
