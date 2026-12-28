# Tiến độ Phase 0

- 22:24 ngày 21/12/2026 · Đã đọc ba trang `interfaces/buttons.md`, `interfaces/display.md` và `interfaces/hardware.md`. Cần viết lại để dễ hiểu, giữ nguyên giao ước và phân biệt phần đã chốt với TBD. Chưa sửa ba tệp và chưa chạy kiểm tra cho lần sửa này. HEAD `ed80913`. Usage Guard PAUSE ở 17% trong cửa sổ 5 giờ, dự kiến reset lúc 22:34:47 cùng ngày. Chờ người dùng yêu cầu tiếp tục và kiểm tra lại hạn mức.

Người dùng đã duyệt bản cập nhật documentation và xác nhận **G0 đã được phê duyệt về phạm vi và kiến trúc cấp cao**. Ngày 2026-12-18, stock USB boot và SSH qua Ethernet trực tiếp **đã xác minh** từ bằng chứng người dùng cung cấp. Bản thử M3 đã chạy với module mẫu trên QEMU. Đã thử sơ bộ nút và LCD trên stock. Triển khai custom trên Pi và benchmark LCD 1.1 vẫn **NOT RUN**. [Bằng chứng](software_n_tools.md#eeprom-firmware-và-usb) · [Q01–Q15 và owner](phase0/00_BASELINE.md#hạng-mục-còn-mở)

| Mốc | Trạng thái | Điều kiện hoặc bằng chứng còn thiếu |
|---|---|---|
| G0 / T00 | Phạm vi đã duyệt | Phê duyệt phạm vi đã ghi nhận. Quyền thiết bị và dữ liệu thực tế theo dõi ở các mốc riêng |
| T01 / T02 | T01 một phần, T02 TODO | Đã xác minh board. Còn LCD, sáu nút, adapter, sơ đồ và pinout thực tế |
| T03a | Một phần | Đã nhận diện USB, Pi và phiên bản EEPROM/firmware. Còn hồ sơ quyền/lịch, backup, nguồn và BOOT_ORDER hiệu lực nếu cần |
| T04a | Đã tổng hợp khảo sát | Đã đối chiếu SHA-256 ảnh theo hồ sơ M2, nguồn và cấu hình của M3, cùng mã C17 và CMake của M5. [Bằng chứng](software_n_tools.md#hồ-sơ-cần-chốt-tại-g1) |
| T03b stock USB boot / BT01 | Đạt phần boot và SSH trên USB khảo sát | Đã xác minh rootfs mở rộng trên USB, boot mount, OS ARM64 và SSH Ethernet. Có cấu hình/file initramfs stock. Kiểm tra boot log nếu cần xác nhận initramfs đã được nạp. BT02 vẫn NOT RUN |
| G1 / T04b | Đã chốt đầu vào theo xác nhận của người phụ trách M3 | [Ảnh, nguồn, toolchain, sysroot và cấu hình](software_n_tools.md#hồ-sơ-cần-chốt-tại-g1). T06 xác minh build context thực tế. |
| G2 / T05 | Đã chốt đầu vào phần cứng cho M3 | [Binding nút và LCD](../kernel/overlays/README.md). Đã biên dịch, ghép DTBO theo hai thứ tự và kiểm tra trên QEMU trial1. Nghiệm thu mạch, driver và ứng dụng trên Pi theo từng owner vẫn chờ log. |
| G3 / T06–T07 | T06 đã build trên VMware, G3 còn mở | Đã kiểm 1.925 module, SDK, hai gói SHA-256 và module nút. Còn kiểm K02 trên máy khác, boot BT03 và quay lui BT04. [Quy trình M3](../kernel/M3.md) |
| G4 / T12–T13 | Đã thử sơ bộ trên stock | Nút và LCD bản đầu đã thử trên Pi. LCD trắng ở SPI 10 MHz và lên hình ở 1 MHz. M4 1.1 đã nhận module stock và build lại cho M3 v1. Còn thử partial update, L04 và đo tốc độ trên Pi. [Driver LCD 1.1](../drivers/st7789/README.md) |
| G5 / T16 | NOT RUN | Tích hợp manual Pi, P0, test SDL, repeat/release gating/RETURN, app non-root và evidence hiệu năng |
| G6 / T18–T19 | NOT RUN | Built-in và regression, readiness, bounded retry, restart/rate limit, cold boot, rollback và manual |
| G7 / T20 | TODO | Freeze, demo, evidence, đóng góp và báo cáo. Ghi rõ giới hạn nếu G6 chưa đạt |

G0 → khảo sát → T03b stock boot → G1 khóa môi trường → G2 chốt phần interface còn thiếu. Stock boot chạy trên USB riêng sau xác nhận quyền, trước G1/G2. Các nhánh độc lập theo scope và phụ thuộc của chúng. Q15 Network Boot/NFS **DEFERRED** và ngoài mọi gate. [Task và gate](progress.md) · [Canvas các gate](canvas/10_gates.canvas)

Q01 đã ghi phản hồi do sinh viên chuyển lại trong cuộc trao đổi 20/12/2026. Ngày 23/12/2026, M3 ghi nhận bộ đầu vào T04b và bàn giao kernel v1 cho T06 cùng hai overlay T11. M3 đã liên kết bản M5 ARM64 với sysroot Pi trên Ubuntu. M2 đã nhận mã nguồn LCD 1.1 và build module bằng SDK `6.18.65-v8-elt-m3-v1`. Boot custom, quay lui và test bản 1.1 trên Pi vẫn chờ. [Quy trình M3](../kernel/M3.md) · [Driver LCD](../drivers/st7789/README.md)

Đã gom thông tin khảo sát và công cụ vào [hardware_info.md](hardware_info.md) và [software.md](software_n_tools.md), đồng thời cập nhật các liên kết. Lượt này kiểm tra tài liệu và liên kết cục bộ.

Tóm lược Phase 0: [Quyết định](phase0/00_BASELINE.md), [Giao ước](phase0/08_INTERFACE_CONTRACTS.md) và [Kiểm thử](phase0/11_TEST_PLAN.md). Trạng thái mốc dùng bảng trên. Owner M1–M5 theo [README](../README.md#phân-công).
