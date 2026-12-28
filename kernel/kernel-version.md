# Kernel Raspberry Pi 4B ARM64

[Hồ sơ đầu vào G1](../docs/software_n_tools.md#hồ-sơ-cần-chốt-tại-g1) · [Cách build và bàn giao](M3.md) · [Kiểm thử](tests/ACCEPTANCE.md).

| Bản | Kernel release | Mục đích |
|---|---|---|
| Stock | `6.18.65+rpt-rpi-v8` | USB đối chứng của M2, module LCD đã nhận từ M4 |
| Thử nghiệm | `6.18.65-v8-elt-m3-trial1` | Kiểm ngoại tuyến và QEMU trên bản Debian cross-build |
| T06 | `6.18.65-v8-elt-m3-v1` | Đã biên dịch bằng GCC Ubuntu đã chốt. Chờ thử boot và rollback trên Pi |
| T18 | `6.18.65-v8-elt-m3-v1-builtin` | Đích tích hợp sau khi xác minh hai module và ứng dụng trên Pi |

Mỗi lần build chính thức tạo `meta/manifest.txt` và `SHA256SUMS` trong gói ngoài Git. Đối chiếu release thật bằng `uname -r`, `vermagic` và CRC với `Module.symvers` của đúng build. Giữ cùng phiên bản kernel, cấu hình và SDK cho M1/M4. Nếu đổi `M3_ID`, thay hậu tố v1 bằng giá trị tương ứng trong toàn bộ lệnh.
