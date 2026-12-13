# Tiến độ Phase 0

G0 đã được duyệt về **phạm vi và kiến trúc cấp cao**. Đây là phê duyệt phạm vi. Khảo sát thực tế, stock USB boot, build, triển khai, test và benchmark đều **NOT RUN**. G1 và G2 chờ bằng chứng và review. [Baseline](phase0/00_BASELINE.md) · [Q01–Q15 và owner](phase0/13_TBD_RISKS.md)

| Mốc | Trạng thái | Điều kiện hoặc bằng chứng còn thiếu |
|---|---|---|
| G0 / T00 | Phạm vi đã duyệt | Phê duyệt phạm vi đã ghi nhận. Q01, quyền thiết bị và dữ liệu thực tế theo dõi ở các mốc riêng |
| T01/T02/T03a/T04a | TODO | Khảo sát hardware và host, xác nhận quyền Pi và USB riêng, nhận diện đúng USB, chuẩn bị backup và image thử |
| T03b stock USB boot | NOT RUN | Đủ điều kiện T03a và image từ T04a. Log stock OS/kernel/rootfs/mount/initramfs và SSH qua LAN hoặc Wi-Fi |
| G1 / T04b | Chờ bằng chứng | M2/M3 dùng khảo sát và stock boot để khóa image Stable/SHA256, stock kernel, kernel commit/config, GCC/toolchain và sysroot. Context build xác minh trong T06/G3 |
| G2 / T05 | Chờ xác minh và review | Phản hồi giảng viên cho driver liên quan, pinout đã xác minh, LCD geometry, DT properties, UAPI edge cases và review owner. Dùng semantics Q09 đã khóa |
| G3 / T06–T07 | NOT RUN | Baseline ARM64 tự build, context đúng, boot trên target và rollback. T08 desktop đi song song theo phụ thuộc |
| G4 / T12–T13 | NOT RUN | Hai module/CLI và DT probe độc lập, debounce/race, màu và geometry, L04 zero-length, số đo driver/SPI khi có dụng cụ |
| G5 / T16 | NOT RUN | Tích hợp manual Pi, P0, test SDL, repeat/release gating/RETURN, app non-root và evidence hiệu năng |
| G6 / T18–T19 | NOT RUN | Built-in và regression, readiness, bounded retry, restart/rate limit, cold boot, rollback và manual |
| G7 / T20 | TODO | Freeze, demo, evidence, đóng góp và báo cáo. Ghi rõ giới hạn nếu G6 chưa đạt |

G0 → khảo sát → T03b stock boot → G1 khóa môi trường → G2 chốt phần interface còn thiếu. Stock boot chạy trên USB riêng sau xác nhận quyền, trước G1/G2. Các nhánh độc lập theo scope và phụ thuộc của chúng. Q15 Network Boot/NFS **DEFERRED** và ngoài mọi gate. [Task và gate](phase0/10_TASKS_GATES.md) · [Mermaid](diagrams/10_gates.mmd)

Việc tiếp theo sau khi người dùng duyệt là khảo sát và ghi bằng chứng theo [checklist phần cứng](hardware-survey.md). Dùng [kế hoạch benchmark](../tests/benchmark-plan.md) khi có môi trường và được giao kiểm thử.
