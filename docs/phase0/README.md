# Embedded Linux Multi-function Terminal — Phase 0 handoff v1.0

Ngày baseline: 2026-12-12. Ngôn ngữ tài liệu: tiếng Việt, thuật ngữ kỹ thuật tiếng Anh. **G0 đã duyệt phạm vi và kiến trúc cấp cao. Bản trong workspace là revision hiện hành Q01–Q15. Gói ZIP lưu snapshot gốc.** Khảo sát và stock USB boot trên USB riêng đã xác nhận quyền đi trước G1/G2. Lượt cập nhật này chỉ sửa tài liệu. Stock boot, flash, build, deploy và test Pi chưa thực hiện. [Tiến độ](../progress.md) · [Gate và task](10_TASKS_GATES.md)

## Bắt đầu ở đây

- [AI_HANDOFF.md](../AI_HANDOFF.md): prompt tự chứa để đưa vào Work/Codex/AI khác; bắt đầu bằng kiểm tra môi trường và kế hoạch, không tự ý viết code trước gate.
- [00_BASELINE.md](00_BASELINE.md): quyết định chính thức, phạm vi, mục tiêu, các lựa chọn bị loại và lý do.
- [01_ARCHITECTURE.md](01_ARCHITECTURE.md): kiến trúc tổng thể và đồ thị phụ thuộc, đầu vào/đầu ra từng khối.
- [02_HARDWARE.md](02_HARDWARE.md): phần cứng, pinout dự kiến, nguồn và kiểm tra.
- [03_BOOT_DEPLOYMENT.md](03_BOOT_DEPLOYMENT.md): boot, USB, rootfs, Network Boot/NFS tham khảo (DEFERRED), systemd, rollback.
- [04_KERNEL_BUILD.md](04_KERNEL_BUILD.md): kernel ARM64, cross-compile, DT, Kconfig/Kbuild, module/built-in.
- [05_BUTTON_DRIVER.md](05_BUTTON_DRIVER.md): IRQ/debounce/state/notify, đồng bộ, lỗi, vòng đời.
- [06_LCD_DRIVER.md](06_LCD_DRIVER.md): SPI framework, init, frame, transfer, cleanup.
- [07_APPLICATION.md](07_APPLICATION.md): app C, SDL2/Pi backend, event loop, UI, graphics, timer, test.
- [08_INTERFACE_CONTRACTS.md](08_INTERFACE_CONTRACTS.md): UAPI LOCKED, chi tiết chưa xác minh và review owner ở G2.
- [09_TEAM_REPO_TOOLS.md](09_TEAM_REPO_TOOLS.md): 5 vai trò, tree, Git, tool matrix, môi trường.
- [10_TASKS_GATES.md](10_TASKS_GATES.md): thứ tự thực hiện, phụ thuộc, gate, lịch 14 ngày, deliverables.
- [11_TEST_PLAN.md](11_TEST_PLAN.md): test case độc lập và tích hợp, tiêu chí, biểu mẫu evidence (chưa chạy).
- [12_VIVA_REPORT.md](12_VIVA_REPORT.md): học từ API xuống bit, truy vết source, báo cáo và demo.
- [13_TBD_RISKS.md](13_TBD_RISKS.md): danh sách chưa chốt, người chịu trách nhiệm, phương án dự phòng.
- [14_REFERENCES.md](14_REFERENCES.md): yêu cầu môn học, bài giảng, tài liệu chính thức.
- [15_DIAGRAMS.md](15_DIAGRAMS.md): toàn bộ sơ đồ Mermaid nhúng Markdown. Các tệp `.mmd` tương ứng nằm trong `diagrams/`, dễ paste vào Mermaid Live Editor, VS Code, Obsidian hoặc AI.

## FigJam

Board chính thức: https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled

Architecture atlas: https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled?node-id=87-1449 (section 87:1449). 123 shape + 61 connector; 7 panel. Sơ đồ cũ được giữ nguyên và có thể chứa lựa chọn lịch sử; khi xung đột sử dụng baseline v1.0 này. Không coi sơ đồ cũ kernel7l.img là target đã chốt. Sơ đồ boot cũ: node 65:614; cây repo: node 70:969. Quy định: [FIGMA_GUIDELINES.md](../references/FIGMA_GUIDELINES.md).

Xem [bảng quyết định Q01–Q15](13_TBD_RISKS.md), [checklist khảo sát](../hardware-survey.md) và [kế hoạch benchmark](../../tests/benchmark-plan.md).

## Quy ước trạng thái

- **LOCKED**: người dùng đã quyết định; không tự ý đổi.
- **PROPOSED**: thiết kế kỹ thuật đề xuất, có thể duyệt/hiệu chỉnh trước triển khai; không biến thành yêu cầu đã xác nhận.
- **TBD**: phải xác minh bằng tài liệu chính thức/thiết bị thật hoặc chủ sở hữu.
- **OPTIONAL**: chỉ triển khai sau P0, không được làm chậm demo.
- **DEFERRED**: tạm hoãn khỏi phạm vi hiện tại. Q15 không lên lịch.
- **NOT RUN**: test chưa thực hiện. Không có PASS giả.

Thứ tự ưu tiên khi xung đột: yêu cầu chính thức của giảng viên → quyết định người dùng đã chốt → hợp đồng được cả nhóm duyệt → thiết kế đề xuất → ví dụ/bài giảng cũ. Nếu mâu thuẫn giữa yêu cầu thầy và baseline, dừng ở gate để thống nhất. Không làm thay đổi dự án IoT của bạn có Pi dùng chung. Không đưa các tài liệu dự án khác vào gói này.
