# 10 — Nhiệm vụ, gate và lịch đề xuất

**G0 đã duyệt** phạm vi và kiến trúc cấp cao. Trình tự chính là **G0 → khảo sát → stock USB boot và ghi nhận thực tế → G1 khóa phiên bản → G2 duyệt contract**. Sau đó, triển khai từng thành phần theo phụ thuộc của task. T01, T03a và T04a có thể khảo sát song song. Việc độc lập như rà tài liệu, kiểm tra host, chuẩn bị schematic và lên kế hoạch desktop không chờ gate của nhánh khác. Cập nhật hiện tại chỉ gồm tài liệu. [Tiến độ](../progress.md) · [Sơ đồ gate](../diagrams/10_gates.mmd)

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

Giữ phần cứng ngoại vi chưa xác minh ở trạng thái TBD trước khi đấu dây liên quan. Nếu giảng viên yêu cầu raw MMIO, dừng phần driver bị ảnh hưởng để nhóm xem xét ADR. Nếu stock boot lỗi, ghi bằng chứng, kiểm tra recovery theo quyền đã xác nhận và giữ nguyên media dùng chung. [Boot guide](../../boot/boot-guide.md) · [TBD theo mốc](13_TBD_RISKS.md)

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

PR ghi lý do, contract bị ảnh hưởng, review của owner, môi trường, lệnh/kết quả thực tế, bằng chứng và rollback khi phù hợp. Q07 benchmark theo [kế hoạch benchmark](../../tests/benchmark-plan.md), tại G4/G5 theo khả năng đo. Dùng task ID trong [tiến độ](../progress.md) và test ID trong evidence. Tách kết quả host/SDL khỏi kết quả thiết bị. Chỉ ghi PASS khi đã chạy và đạt. Manifest tích hợp tham chiếu commit của các thành phần.
