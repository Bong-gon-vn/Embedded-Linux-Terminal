# Tiến độ Phase 0

- 22:24 ngày 21/12/2026 · Đã đọc ba trang `interfaces/buttons.md`, `interfaces/display.md` và `interfaces/hardware.md`. Cần viết lại để dễ hiểu, giữ nguyên giao ước và phân biệt phần đã chốt với TBD. Chưa sửa ba tệp và chưa chạy kiểm tra cho lần sửa này. HEAD `ed80913`. Usage Guard PAUSE ở 17% trong cửa sổ 5 giờ, dự kiến reset lúc 22:34:47 cùng ngày. Chờ người dùng yêu cầu tiếp tục và kiểm tra lại hạn mức.

Người dùng đã duyệt bản cập nhật documentation và xác nhận **G0 đã được phê duyệt về phạm vi và kiến trúc cấp cao**. Ngày 2026-12-18, stock USB boot và SSH qua Ethernet trực tiếp **đã xác minh** từ bằng chứng người dùng cung cấp. Bản thử M3 đã chạy với module mẫu trên QEMU. Triển khai custom trên Pi, thử ngoại vi thật và benchmark vẫn **NOT RUN**. [Bằng chứng](software_n_tools.md#eeprom-firmware-và-usb) · [Q01–Q15 và owner](phase0/00_BASELINE.md#hạng-mục-còn-mở)

| Mốc | Trạng thái | Điều kiện hoặc bằng chứng còn thiếu |
|---|---|---|
| G0 / T00 | Phạm vi đã duyệt | Phê duyệt phạm vi đã ghi nhận. Quyền thiết bị và dữ liệu thực tế theo dõi ở các mốc riêng |
| T01 / T02 | T01 một phần, T02 TODO | Đã xác minh board. Còn LCD, sáu nút, adapter, sơ đồ và pinout thực tế |
| T03a | Một phần | Đã nhận diện USB, Pi và phiên bản EEPROM/firmware. Còn hồ sơ quyền/lịch, backup, nguồn và BOOT_ORDER hiệu lực nếu cần |
| T04a | Một phần | M3 đã đối chiếu commit, hash ảnh tham chiếu, toolchain và sysroot thử. M2 kiểm lại ảnh USB gốc, M5 xác nhận thư viện app. [Hồ sơ và lệnh kiểm](software_n_tools.md#hồ-sơ-cần-chốt-tại-g1) |
| T03b stock USB boot / BT01 | Đạt phần boot và SSH trên USB khảo sát | Đã xác minh rootfs mở rộng trên USB, boot mount, OS ARM64 và SSH Ethernet. Có cấu hình/file initramfs stock. Kiểm tra boot log nếu cần xác nhận initramfs đã được nạp. BT02 vẫn NOT RUN |
| G1 / T04b | Chờ bằng chứng | M2/M3 dùng khảo sát và stock boot để khóa image Stable/SHA256, stock kernel, kernel commit/config, GCC/toolchain và sysroot. Context build xác minh trong T06/G3 |
| G2 / T05 | Chờ xác minh và review | Q01 đã xác nhận phạm vi framework. Còn pinout, LCD geometry, DT properties, lifecycle, concurrency, unbind và `read/poll` đang chờ. Dùng semantics Q09 đã khóa và review owner |
| G3 / T06–T07 | NOT RUN | Baseline ARM64 tự build, context đúng, boot trên target và rollback. T08 desktop đi song song theo phụ thuộc |
| G4 / T12–T13 | NOT RUN | Hai module/CLI và DT probe độc lập, debounce/race, màu và geometry, L04 zero-length, số đo driver/SPI khi có dụng cụ |
| G5 / T16 | NOT RUN | Tích hợp manual Pi, P0, test SDL, repeat/release gating/RETURN, app non-root và evidence hiệu năng |
| G6 / T18–T19 | NOT RUN | Built-in và regression, readiness, bounded retry, restart/rate limit, cold boot, rollback và manual |
| G7 / T20 | TODO | Freeze, demo, evidence, đóng góp và báo cáo. Ghi rõ giới hạn nếu G6 chưa đạt |

G0 → khảo sát → T03b stock boot → G1 khóa môi trường → G2 chốt phần interface còn thiếu. Stock boot chạy trên USB riêng sau xác nhận quyền, trước G1/G2. Các nhánh độc lập theo scope và phụ thuộc của chúng. Q15 Network Boot/NFS **DEFERRED** và ngoài mọi gate. [Task và gate](progress.md) · [Mermaid](diagrams/10_gates.md)

Q01 đã ghi phản hồi do sinh viên chuyển lại trong cuộc trao đổi 20/12/2026. M2/M3 tiếp tục hồ sơ nguồn cho G1 song song với M1/M4 khảo sát LCD/nút. M5 phối hợp M3 xác minh sysroot và thư viện Pi app. Ngày 22/12/2026, M3 đã truy xuất commit từ changelog của gói stock. M2/M3 chưa chốt đầu vào tại G1. T06 tạo build context sau G1. T09–T11 tiếp tục theo dependency G2. [Checklist](hardware_info.md#xác-minh-và-bàn-giao) · [Q01](phase0/00_BASELINE.md#lịch-sử-q01) · [Bằng chứng laptop](software_n_tools.md#laptop-và-kiểm-thử-c17)

Đã gom thông tin khảo sát và công cụ vào [hardware_info.md](hardware_info.md) và [software.md](software_n_tools.md), đồng thời cập nhật các liên kết. Lượt này kiểm tra tài liệu và liên kết cục bộ.

Tóm lược Phase 0: [Quyết định](phase0/00_BASELINE.md), [Giao ước](phase0/08_INTERFACE_CONTRACTS.md) và [Kiểm thử](phase0/11_TEST_PLAN.md). Trạng thái mốc dùng bảng trên. Owner M1–M5 theo [README](../README.md#phân-công).
