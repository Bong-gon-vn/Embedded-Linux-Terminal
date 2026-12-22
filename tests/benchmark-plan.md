# Kế hoạch benchmark Q07 — NOT RUN

Đo chi phí tài nguyên, chất lượng hiển thị và độ trễ của luồng nút → app → LCD. Dùng kết quả để đánh giá cấu hình SPI hợp lệ và ảnh hưởng của các thành phần. Mọi ô kết quả để trống đến khi đo. [Q07 và owner](../docs/phase0/00_BASELINE.md#hạng-mục-còn-mở) · [Test plan](../docs/phase0/11_TEST_PLAN.md)

Snapshot RAM, nhiệt độ, clock và mạng ngày 2026-12-18 là thông tin môi trường. Benchmark Q07 và stress/đo công suất vẫn **NOT RUN**. [Bằng chứng khảo sát](../docs/hardware_info.md#snapshot-hệ-thống)

## Môi trường cần ghi

Board/revision/RAM, nguồn và USB, OS image/hash, kernel commit/config/KERNELRELEASE, module hoặc built-in, app commit/build/flags, toolchain, sysroot, overlay, LCD model/geometry, workload, cooling/nhiệt độ ban đầu, SPI controller/CS/mode/clock cấu hình, dụng cụ và phương pháp đồng bộ thời gian. Ghi kết quả Pi và SDL riêng. SDL chỉ đo host/render mô phỏng.

## Quy trình

1. Chỉ chạy sau khi môi trường, wiring và quyền sử dụng ở mốc tương ứng đã được xác nhận. Cố định workload, điều kiện làm mát, phương pháp lấy mẫu, warm-up và cửa sổ đo cho các lần so sánh.
2. Đo idle và các kịch bản thống nhất gồm frame màu/corners, render liên tục và thao tác nút trong lúc truyền frame. Với mỗi cấu hình, lặp nhiều lượt, ghi số mẫu, median, p95 khi đủ mẫu, min/max, độ phân tán và lỗi. Ghi riêng lượt lỗi hoặc không có dụng cụ.
3. Bắt đầu từ clock thấp hợp lệ theo datasheet, chỉ tăng trong giới hạn đã xác minh. Ghi riêng clock cấu hình, clock đo trên SCLK và throughput hiệu dụng. Kiểm correctness và tín hiệu ở mỗi mức trước khi so sánh tốc độ.
4. Tách thời gian render, thời gian syscall `write()`, thời gian trên bus và frame rate. Đo input latency theo cặp mốc đã ghi, ví dụ cạnh vật lý → stable notification → action → hiển thị. Nếu thiếu mốc vật lý, ghi rõ khoảng đo phần mềm.
5. Đánh dấu riêng số lý thuyết. Payload frame = width × height × 2 theo geometry đã duyệt. Ước tính thời gian payload thuần từ số bit chia SCLK, bỏ qua command, CS, khoảng trống, scheduling và copy. Throughput hiệu dụng lấy byte payload thành công chia thời gian đo với cửa sổ đã ghi. ROM/EEPROM không tính là dung lượng tăng trực tiếp khi tăng SPI clock.

## Bảng kết quả

| Chỉ số | Owner | Công cụ hoặc cách đo | Kết quả |
|---|---|---|---|
| GPIO waveform, mức áp, dòng, độ trễ nút | M1 | Logic analyzer/oscilloscope, đồng hồ đo khi có | |
| USB dung lượng, usage, RAM tổng, nhiệt độ, trạng thái deploy | M2 | `df`, `du`, `free`, procfs, `vcgencmd` khi phù hợp | |
| CPU usage, RAM toàn hệ thống và ảnh hưởng kernel config | M3 | `top`, `pidstat`, `free`, procfs, so sánh cùng workload | |
| Kích thước Kernel Image, module và footprint storage | M3/M2 | `stat`, `du`, ghi file size và dung lượng chiếm trên filesystem | |
| SPI clock cấu hình, clock đo, throughput và frame transfer time | M4 | DT/config, logic analyzer, timestamps monotonic | |
| Driver buffer RAM, lỗi SPI, màu/corners/offset | M4 | Ghi số byte buffer theo build, logs/trace, ảnh mẫu hiển thị | |
| RAM app, FPS, input latency, render và `write()` | M5 | `ps`, `pidstat`, procfs, monotonic timestamps và đếm frame hoàn tất | |
| Nhiệt độ theo tải, điện năng idle/tải nếu có dụng cụ | M2/M1 | Thermal telemetry, power meter, ghi công suất và thời lượng | |
