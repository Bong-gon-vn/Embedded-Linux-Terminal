# Lưu ý khi khởi động Raspberry Pi từ USB

- **Trước khi boot:** Dùng nguồn phù hợp và USB riêng của đồ án. Trước khi ghi image, đối chiếu model, dung lượng hoặc serial của USB và sao lưu dữ liệu cần giữ.
- **Khi boot:** Giữ nguyên cấu hình EEPROM nếu Pi đã boot được từ USB. Chỉ đổi EEPROM khi chủ thiết bị đồng ý, vì cấu hình này dùng chung cho cả Pi.
- **Sau khi boot:** Kiểm tra Pi đang chạy đúng kernel và ổ gốc `/` nằm trên USB đã chọn. Nếu cần thao tác từ xa, kiểm tra SSH trước khi tiếp tục.
- **Nếu boot lỗi:** Ghi lại thông báo hoặc log có sẵn. Thử lại với bộ boot đã chạy tốt. Khi khôi phục kernel, dùng cùng bộ Image, Device Tree và module tương ứng.

[Bằng chứng boot USB và cấu hình khảo sát](../docs/software_n_tools.md#eeprom-firmware-và-usb) · [Sơ đồ boot](../docs/canvas/02_boot.canvas)
