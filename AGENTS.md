# Hướng dẫn làm việc trong Embedded-Linux-Terminal

## Thứ tự đọc

1. [README](README.md), [tiến độ/gate](docs/progress.md), [mục lục Phase 0](docs/phase0/README.md), [yêu cầu môn học](docs/references/Final%20Project%20Description%20HK1-26-27.pdf).
2. [Baseline và ADR](docs/phase0/00_BASELINE.md), [kiến trúc và Mermaid](docs/architecture.md), [AI handoff](docs/AI_HANDOFF.md).
3. [Interface Contract](docs/phase0/08_INTERFACE_CONTRACTS.md), [TBD](docs/phase0/13_TBD_RISKS.md), [gate/task](docs/phase0/10_TASKS_GATES.md), [test plan](docs/phase0/11_TEST_PLAN.md) và phần chuyên trách.

## Ràng buộc kiến trúc và ownership

- Theo ADR LOCKED: Pi 4 ARM64/Raspberry Pi OS Lite 64-bit, USB-first, không U-Boot, hai DT Overlay độc lập, hai custom character devices, GPIO descriptor + IRQ hai cạnh + State & Notification, hardware SPI/ST7789 + Full Frame, C17/graphics tự viết/CMake + Ninja, SDL2 desktop và Pi backend, Kbuild/cross-build, module trước built-in, systemd và manual. Giữ MVP đã duyệt. [Baseline](docs/phase0/00_BASELINE.md)
- M1 sở hữu hardware và Button Driver, M2 boot/deploy/SSH/rollback/systemd và tích hợp, M3 kernel/DT/build context, M4 LCD Driver, M5 core/graphics/backends. Chuyển thay đổi qua các owner bị ảnh hưởng. [Phân công](docs/phase0/09_TEAM_REPO_TOOLS.md)
- LOCKED chỉ thay đổi qua ADR được duyệt. PROPOSED cần review trước code. TBD ghi owner và bằng chứng cần có. DEFERRED nằm ngoài scope hiện tại, NOT RUN là chưa chạy test. Q15 Network Boot/NFS DEFERRED. [Quyết định Q01–Q15](docs/phase0/13_TBD_RISKS.md) Ưu tiên yêu cầu giảng viên, quyết định đã chốt, contract đã duyệt, rồi đề xuất/tham khảo. Ghi mâu thuẫn và dừng để người dùng quyết định nếu ảnh hưởng gate.
- Giữ ranh giới giữa app, kernel và phần cứng. Dùng API subsystem Linux và tự viết logic ngoại vi. Q01 vẫn chờ giảng viên. Nếu yêu cầu raw MMIO, trình thay đổi trước khi viết driver. Không truy cập MMIO cạnh tranh với controller. Trace theo source commit đã chọn, từ API qua subsystem/controller tới thanh ghi, bit, polarity, timing và ngữ cảnh thực thi. [Viva và source trace](docs/phase0/12_VIVA_REPORT.md)
- Không tự sửa wire format, device node, semantics, DT binding hoặc backend API. Review M1+M5 cho button, M4+M5 cho LCD, M1+M3+M4 cho hardware/DT, M2+M3 cho deployment/build. Thay đổi đã duyệt cập nhật contract, sơ đồ và test liên quan.

## Làm việc theo gate

- G0 đã duyệt phạm vi và kiến trúc. Lập kế hoạch theo task ID, owner, phụ thuộc, test và rollback. Sau khảo sát, T03b stock USB boot có thể chạy trước G1/G2 khi đã xác nhận quyền dùng Pi và USB riêng. T04b mới khóa phiên bản tại G1. G2 duyệt các phần phụ thuộc contract. Việc độc lập theo scope và phụ thuộc riêng. [Gate và task](docs/phase0/10_TASKS_GATES.md)
- Kiểm tra phạm vi lượt hiện tại và dừng ở gate cần người dùng xác nhận. Flash USB, deploy kernel hay sửa EEPROM chỉ thực hiện trong lượt được phép và khi đã xác nhận quyền tương ứng. Giữ riêng media và dự án dùng chung Pi. TBD ghi owner và mốc cần dữ liệu. Quy tắc LCD đã chốt: `write(count = 0)` trả 0 và không SPI. [TBD](docs/phase0/13_TBD_RISKS.md) · [L04](docs/phase0/11_TEST_PLAN.md#l04)
- Dùng build context khớp source/config/toolchain/release, generated headers và `Module.symvers`. Dùng target headers/context, build/cache riêng theo compiler và target. Giữ test host/SDL và test Pi riêng. Ghi test đã chạy, kết quả, môi trường và evidence. Dùng NOT RUN/BLOCKED khi chưa kiểm chứng. [Kernel build](docs/phase0/04_KERNEL_BUILD.md) · [Test plan](docs/phase0/11_TEST_PLAN.md)
- Dùng Feature Branch theo task + Pull Request khi được phép. PR ghi lý do, contract ảnh hưởng, bằng chứng và rollback. Owner liên quan review trước merge. Không tự commit/push/merge hay force-push main. Không đưa credentials, upstream kernel đầy đủ hoặc build/runtime artifacts vào Git. [Quy trình Git](docs/phase0/09_TEAM_REPO_TOOLS.md)
