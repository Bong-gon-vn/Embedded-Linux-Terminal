# Hướng dẫn làm việc trong Embedded-Linux-Terminal

## Thứ tự đọc

1. [README](README.md), [tiến độ/gate](docs/progress.md), [yêu cầu môn học](docs/references/Final%20Project%20Description%20HK1-26-27.pdf).
2. [Phần cứng](docs/hardware_info.md), [phần mềm và công cụ](docs/software_n_tools.md), [Baseline và ADR](docs/phase0/00_BASELINE.md), [kiến trúc và Mermaid](docs/architecture.md).
3. [Interface Contract](docs/phase0/08_INTERFACE_CONTRACTS.md), [TBD](docs/phase0/00_BASELINE.md#hạng-mục-còn-mở), [gate/task](docs/progress.md), [test plan](docs/phase0/11_TEST_PLAN.md) và phần chuyên trách.

## Tài liệu Markdown và Obsidian Canvas

- Áp dụng cho bản mẫu B và bộ tài liệu A. Markdown (`.md`) là nguồn duy nhất của nội dung kỹ thuật đang duy trì. Dùng lại tài liệu theo thành phần hoặc chức năng. Chỉ tách khi một phần có phạm vi đủ riêng để đọc và bảo trì độc lập. Giữ tài liệu lịch sử và dẫn về nguồn hiện hành khi phù hợp.
- Canvas (`.canvas`) lưu bố cục, màu sắc, kích thước, nhóm, đường nối và tham chiếu. Ưu tiên node `type: "file"` trỏ đến Markdown theo đường dẫn trong vault. Nhiều Canvas có thể trỏ tới cùng một tệp. Chỉ dùng heading hoặc block sau khi đã xác minh trong Obsidian.
- Text node chỉ chứa tiêu đề, chú thích bố cục hoặc chỉ dẫn ngắn. Nhãn đường nối chỉ nêu quan hệ giao tiếp hoặc điều hướng. Không chép nội dung kỹ thuật vào Canvas và không tạo JSON trung gian chứa bản sao nội dung.
- Khi đổi thông số hoặc nội dung mà kiến trúc và liên kết giữ nguyên, chỉ sửa Markdown. Khi cần chỉnh Canvas, giữ ID, tọa độ, kích thước, màu, group, đường nối không liên quan và trường chưa biết. Kiểm tra thay đổi đồng thời trước khi ghi và chỉ chỉnh vùng liên quan.
- Tra mục lục và tìm theo nhiệm vụ trước khi đọc sâu. Bắt đầu với [README](README.md) và [tiến độ](docs/progress.md). Khi có Canvas, kiểm tra cấu trúc và liên kết cục bộ, rồi xác minh hiển thị riêng trong Obsidian.

## Ràng buộc kiến trúc và ownership

- Theo [ADR LOCKED](docs/phase0/00_BASELINE.md) và các giao ước đã duyệt. Cập nhật thông tin linh kiện, thông số và dữ liệu khảo sát trong [hardware_info.md](docs/hardware_info.md). Ghi thành phần phần mềm, môi trường, phiên bản và công cụ trong [software.md](docs/software_n_tools.md). Các trang khác dẫn về hai nguồn này khi cần thông số chi tiết.
- M1 sở hữu hardware và Button Driver, M2 boot/deploy/SSH/rollback/systemd và tích hợp, M3 kernel/DT/build context, M4 LCD Driver, M5 core/graphics/backends. Chuyển thay đổi qua các owner bị ảnh hưởng. [Phân công](README.md#phân-công)
- LOCKED chỉ thay đổi qua ADR được duyệt. PROPOSED cần review trước code. TBD ghi owner và bằng chứng cần có. DEFERRED nằm ngoài scope hiện tại, NOT RUN là chưa chạy test. Q15 Network Boot/NFS DEFERRED. [Quyết định Q01–Q15](docs/phase0/00_BASELINE.md#hạng-mục-còn-mở) Ưu tiên yêu cầu giảng viên, quyết định đã chốt, contract đã duyệt, rồi đề xuất/tham khảo. Ghi mâu thuẫn và dừng để người dùng quyết định nếu ảnh hưởng gate.
- Giữ ranh giới giữa app, kernel và phần cứng. Dùng API subsystem Linux và tự viết logic ngoại vi. Q01 đã xác nhận được dùng hàm hỗ trợ Linux khi nhóm tự viết device driver. Nếu yêu cầu môn học thay đổi, trình ADR trước khi đổi thiết kế. Không truy cập MMIO cạnh tranh với controller. Trace theo source commit đã chọn, từ API qua subsystem/controller tới thanh ghi, bit, polarity, timing và ngữ cảnh thực thi. [Phản hồi Q01](docs/phase0/00_BASELINE.md#lịch-sử-q01) · [Viva và source trace](docs/phase0/00_BASELINE.md#yêu-cầu-môn-học)
- Không tự sửa wire format, device node, semantics, DT binding hoặc backend API. Review M1+M5 cho button, M4+M5 cho LCD, M1+M3+M4 cho hardware/DT, M2+M3 cho deployment/build. Thay đổi đã duyệt cập nhật contract, sơ đồ và test liên quan.

## Làm việc theo gate

- G0 đã duyệt phạm vi và kiến trúc. Lập kế hoạch theo task ID, owner, phụ thuộc, test và rollback. Sau khảo sát, T03b stock USB boot có thể chạy trước G1/G2 khi đã xác nhận quyền dùng Pi và USB riêng. T04b mới khóa phiên bản tại G1. G2 duyệt các phần phụ thuộc contract. Việc độc lập theo scope và phụ thuộc riêng. [Gate và task](docs/progress.md)
- Kiểm tra phạm vi lượt hiện tại và dừng ở gate cần người dùng xác nhận. Flash USB, deploy kernel hay sửa EEPROM chỉ thực hiện trong lượt được phép và khi đã xác nhận quyền tương ứng. Giữ riêng media và dự án dùng chung Pi. TBD ghi owner và mốc cần dữ liệu. Quy tắc LCD đã chốt: `write(count = 0)` trả 0 và không SPI. [TBD](docs/phase0/00_BASELINE.md#hạng-mục-còn-mở) · [L04](docs/phase0/11_TEST_PLAN.md#l04)
- Dùng build context khớp source/config/toolchain/release, generated headers và `Module.symvers`. Dùng target headers/context, build/cache riêng theo compiler và target. Giữ test host/SDL và test Pi riêng. Ghi test đã chạy, kết quả, môi trường và evidence. Dùng NOT RUN/BLOCKED khi chưa kiểm chứng. [Kernel build](docs/software_n_tools.md#build-kernel-và-device-tree) · [Test plan](docs/phase0/11_TEST_PLAN.md)
- Dùng Feature Branch theo task + Pull Request khi được phép. PR ghi lý do, contract ảnh hưởng, bằng chứng và rollback. Owner liên quan review trước merge. Không tự commit/push/merge hay force-push main. Không đưa credentials, upstream kernel đầy đủ hoặc build/runtime artifacts vào Git. [Quy trình Git](README.md#phân-công)
