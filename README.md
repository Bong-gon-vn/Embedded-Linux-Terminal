# Embedded Linux Multi-function Terminal

Đồ án nhóm năm thành viên xây dựng terminal Linux nhúng với phần nhập bằng nút và hiển thị LCD. [Yêu cầu môn học](docs/references/Final%20Project%20Description%20HK1-26-27.pdf)

**G0 đã duyệt** phạm vi và kiến trúc cấp cao. Stock USB boot và SSH Ethernet đã được xác minh. G1 đang chờ khóa môi trường build. G2 chờ xác minh ngoại vi và giao ước. [Tiến độ](docs/progress.md)

## Kiến trúc

Xem [kiến trúc](docs/architecture.md) để theo luồng từ phần cứng qua kernel đến ứng dụng.

## Cấu trúc repository

| Thư mục | Nội dung |
|---|---|
| `hardware/` | Tệp sơ đồ mạch |
| `boot/` | Boot, SSH, deployment, recovery, tham khảo Network Boot/NFS đã DEFERRED |
| `kernel/` | Cấu hình, patch, overlay và build |
| `drivers/` | Button và ST7789, Kconfig/Kbuild |
| `application/` | Core, graphics, apps và backend Pi/desktop |
| `interfaces/` | Giao ước button, display và hardware/DT |
| `tests/` | Kiểm thử phần cứng, driver và tích hợp |
| `docs/` | Thông tin phần cứng, phần mềm, sơ đồ, tiến độ và tài liệu tham khảo |

[Cây thư mục](tree.txt)

## Phân công

| Vai trò | Phụ trách |
|---|---|
| M1 | Hardware, schematic, pinout, Button Driver và test độc lập |
| M2 | USB boot, SSH, deployment, rollback, systemd và tích hợp |
| M3 | Phiên bản kernel, cross-build, Device Tree và build context |
| M4 | ST7789, đặc tính panel, LCD Driver và test độc lập |
| M5 | Ứng dụng C, graphics, SDL2 desktop và Pi backend |

Tên thành viên và lịch sử dụng Pi còn TBD. [Đầu ra từng người và thứ tự tích hợp](docs/architecture.md#chia-việc-và-tích-hợp) · [Quy trình làm việc](AGENTS.md#làm-việc-theo-gate)

## Đọc tài liệu

1. Xem [phần cứng](docs/hardware_info.md) và [phần mềm, công cụ](docs/software_n_tools.md).

2. Mở [tiến độ](docs/progress.md), [quyết định](docs/phase0/00_BASELINE.md), [giao ước giao tiếp](docs/phase0/08_INTERFACE_CONTRACTS.md) hoặc [kế hoạch kiểm thử](docs/phase0/11_TEST_PLAN.md) theo công việc.

Xem [danh sách sơ đồ Canvas](docs/obsidian_guide.md) trong Obsidian.
