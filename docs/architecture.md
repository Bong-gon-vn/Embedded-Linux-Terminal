# Kiến trúc hệ thống

Pi đọc sáu nút và hiển thị lên LCD. Hai driver chạy trong **kernel** (lõi Linux). Ứng dụng chạy bên ngoài kernel và quyết định nội dung cần hiển thị. [Giao ước giữa app và driver](phase0/08_INTERFACE_CONTRACTS.md)

## Luồng và ranh giới

### 1. Khi bật Pi

Pi đọc USB, nạp kernel Linux rồi mở hệ thống tệp để chạy các chương trình. Khi hai driver đã sẵn sàng, ứng dụng có thể mở thiết bị nút và LCD. Nhóm đã xác minh Pi khởi động từ USB với Raspberry Pi OS nguyên bản. Luồng có kernel và driver tự build vẫn cần kiểm thử. [Lưu ý boot](../boot/boot-guide.md) · [Bằng chứng khảo sát](software_n_tools.md#eeprom-firmware-và-usb)

### 2. Khi bấm UP

Giả sử đang ở menu và bạn nhấn UP để chuyển lựa chọn lên một dòng.

1. **Nút bấm.** Tín hiệu trên chân GPIO đổi mức. Linux báo cho driver nút bằng một ngắt (IRQ).
2. **Driver nút.** Chờ tín hiệu ổn định để lọc rung tiếp điểm. Nếu UP đang được nhấn, driver cập nhật trạng thái và báo cho ứng dụng đang chờ.
3. **Ứng dụng.** Đọc một byte từ `/dev/project_buttons`. Bit 0 bằng 1 nghĩa là UP đang nhấn. App chuyển vị trí chọn lên và vẽ lại khung hình trong RAM.
4. **Driver LCD.** App gửi cả khung hình vào `/dev/project_lcd`. Driver gửi dữ liệu qua SPI, đường truyền nối Pi với LCD. Màn hình hiển thị vị trí chọn mới.

```mermaid
flowchart TB
    A["Bạn nhấn UP"] --> B["Driver nút báo trạng thái mới"]
    B --> C["Ứng dụng đổi lựa chọn và vẽ lại"]
    C --> D["Driver LCD gửi khung hình qua SPI"]
    D --> E["LCD hiển thị lựa chọn mới"]
```

App quyết định **vẽ gì**. Driver lo **đọc nút và chuyển ảnh** giữa Linux và phần cứng. Trên laptop, SDL2 dùng bàn phím và cửa sổ để thử cùng logic menu. [Giao ước nút và LCD](phase0/08_INTERFACE_CONTRACTS.md)

### 3. Khi build và đưa bản mới lên Pi

Laptop biên dịch kernel, driver và app cho Pi. Nhóm đóng gói kernel, cấu hình phần cứng và module cùng phiên bản rồi mới đưa lên USB để thử boot. Thử driver dạng module trước, sau đó mới tích hợp vào kernel. [Quy trình build](software_n_tools.md#build-kernel-và-device-tree) · [Tiến độ](progress.md)

## Kiến trúc tổng thể 5 tầng

| Tầng           | Việc chính                                                                          |
| -------------- | ----------------------------------------------------------------------------------- |
| Phần cứng · M1 | Pi, sáu nút, dây nối và màn hình. [Thông tin phần cứng](hardware_info.md)           |
| Khởi động · M2 | Chuẩn bị USB, khởi động Pi và đưa app lên chạy. [Boot guide](../boot/boot-guide.md) |
| Kernel · M3    | Cho driver dùng GPIO, SPI và cấu hình phần cứng.                                    |
| Driver · M1/M4 | Đọc nút và truyền hình sang LCD. Hai driver chạy trong kernel.                      |
| Ứng dụng · M5  | Xử lý phím, menu và nội dung hiển thị.                                              |

[Sơ đồ đầy đủ](diagrams/01_system.md) · [Sơ đồ boot](diagrams/02_boot.md) · [Sơ đồ build](diagrams/08_build_module.md)

## Chia việc và tích hợp

Lấy một việc để cả nhóm cùng thử: **bấm nút UP trên Pi, dòng chọn trên LCD đi lên một dòng**.

| Ai     | Làm phần nào                                                                                                                                                                                                                                  |
| ------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **M1** | Đấu nút và viết Button Driver. vd: bấm UP, chương trình thử đọc được `0x01` vì UP ở bit 0.<br>nút nhấn tích cực mức thấp<br>làm mạch, thiết kế mạch, hàn mạch.<br>làm file driver .ko để nạp khi kernel đang chạy                             |
| **M5** | Viết app. vd: khi đọc thấy UP, app đổi dòng chọn rồi vẽ một khung RGB565. Có thể thử menu bằng bàn phím và cửa sổ SDL2 trên laptop trước.                                                                                                     |
| **M4** | Viết LCD Driver. Gửi một khung RGB565 mẫu thì LCD hiện đúng hình. Có thể thử bằng chương trình nhỏ trước khi có app.<br>làm file driver .ko để nạp khi kernel đang chạy                                                                       |
| **M3** | Chuẩn bị kernel và Device Tree để Pi biết nút và LCD nối ở đâu. Giao bộ tệp build kernel cho M1 và M4 để hai driver khớp kernel chạy trên Pi.<br>khi m1 và m4 test xong thì build-in 2 cái driver kia vào kernel luôn khỏi nạp lẻ .ko nữa<br> |
| **M2** | Chuẩn bị USB, cho Pi chạy kernel của M3, nạp hai driver rồi mở app của M5. Bấm UP trên Pi để thử cả luồng.                                                                                                                                    |

| Người ta (bản có sẵn)                           | M3 làm thêm                                                                       |
| ----------------------------------------------- | --------------------------------------------------------------------------------- |
| Không biết nhóm bạn có nút và LCD, nối chân nào | Viết **Device Tree overlay**, tức file khai báo "nút ở chân này, LCD ở chân kia"  |
| Đưa bạn kernel đã nấu chín                      | Có **bếp riêng**: mã nguồn, cấu hình, công cụ để nhóm tự build lại bất cứ lúc nào |
| Không chứa driver của nhóm                      | Sau này **build driver của M1, M4 vào thẳng trong kernel**                        |
|                                                 |                                                                                   |

### Sản phẩm từng người để ở đâu?

Ví dụ, M4 để **code driver LCD** trong `repo/drivers/st7789/`. Khi build xong, M4 gửi **file `.ko`** cho M2. M2 gom file chạy thử vào thư mục `artifacts/`, ngang hàng với `repo/`.

| Ai     | Trong `repo/` (đưa lên Git)                                                                                                              | Ngoài `repo/` (file build và bàn giao)                                                                                                                   |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **M1** | Sơ đồ mạch trong `hardware/schematic/`, pinout trong `docs/hardware_info.md`, code nút trong `drivers/buttons/`                          | Module nút `.ko` và kết quả thử                                                                                                                          |
| **M2** | Hướng dẫn trong `boot/boot-guide.md`, script deploy và cấu hình `systemd` trong `boot/deploy/`, bài thử chung trong `tests/integration/` | Gom một bộ chạy thử trong `artifacts/` cùng log, danh sách phiên bản và bộ đã chạy tốt để quay lui                                                       |
| **M3** | Cấu hình, script build và overlay trong `kernel/configs/`, `kernel/build/` và `kernel/overlays/`                                         | Mã nguồn Linux đầy đủ trong `linux-source/`, bộ tệp build kernel trong `kernel-build/`. Giao `Image`, `.dtb`, `.dtbo` và bộ module cùng phiên bản cho M2 |
| **M4** | Code LCD trong `drivers/st7789/`. Code chương trình thử hai driver do M1/M4 đặt trong `tests/drivers/`                                   | Module LCD `.ko` và kết quả thử                                                                                                                          |
| **M5** | Code C, header và cấu hình CMake trong `application/`                                                                                    | File chạy `elt-terminal` ARM64 cho M2. Bản SDL2 để riêng để thử trên laptop                                                                              |

Khi ghép, M2 nhận file từ từng người và có thể gom mỗi lượt vào `artifacts/<bản-thử>/`. Ghi kernel release và phiên bản của từng phần để lần sau ghép lại đúng bộ. Các file đã build như `.ko`, `Image` và `elt-terminal` nằm ngoài Git.

## Chi tiết
### M5
M5 dùng CMake + Ninja để build ra file elt-terminal. Định dạng cần bàn giao là ELF 64-bit executable cho Linux ARM64 (AArch64). Tên file có thể để nguyên elt-terminal, không cần đuôi .arm hay .elf.
M5 viết app bằng C17. M5 giao mã nguồn cho nhóm và giao file chương trình đã build cho M2 để chạy trên Pi.
main.c là một file mã nguồn, thường là chỗ chương trình bắt đầu. App có thể có thêm các file .c và .h cho menu, vẽ ảnh, xử lý nút và giao tiếp với driver. M5 dùng CMake + Ninja để build các file đó thành chương trình chạy được.
M5 có hai bản build:
Bản laptop (SDL2)	Thử menu bằng bàn phím và cửa sổ trên laptop trong lúc nhóm đang làm nút và LCD.
Bản Pi (ARM64)	M2 chép file chương trình sang Pi và chạy. App đọc /dev/project_buttons, xử lý phím rồi gửi ảnh RGB565 vào /dev/project_
tao - M2 tự gọi 1 cái file duy nhất của m để chạy trên con pi

Hiện nhóm đã xác minh boot USB và SSH bằng Raspberry Pi OS nguyên bản. G1/G2 còn mở. Thử riêng hai driver thuộc G4, ghép app trên Pi thuộc G5. [Tiến độ](progress.md) · [Giao ước](phase0/08_INTERFACE_CONTRACTS.md) · [Kế hoạch kiểm thử](phase0/11_TEST_PLAN.md) · [Quy trình Git](../AGENTS.md#làm-việc-theo-gate)
### M3
**M3 chuẩn bị bộ tệp của đúng kernel chạy trên Pi. M4 dùng bộ đó để biên dịch code C của driver thành `.ko`.**
Công cụ build tên là **Kbuild**, có sẵn trong mã nguồn Linux. M3 chuẩn bị cấu hình và các tệp sinh ra khi build kernel. M4 viết code driver và một `Makefile` nhỏ để Kbuild biết cần biên dịch file nào.
Ví dụ: M4 viết `lcd.c` → Kbuild dùng bộ tệp kernel của M3 → tạo `project_lcd.ko` → M2 nạp module đó trên Pi.
Lý do phải dùng bộ tệp của M3 là để `.ko` **khớp với kernel mà M2 boot**.

## Nguyên tắc triển khai
### Driver nút báo trạng thái ổn định

- Khi nút được nhấn hoặc thả, ngắt GPIO chỉ đặt lại lịch kiểm tra cho **nút đó**. Sau khi tín hiệu yên khoảng **20 ms** theo mặc định, driver đọc lại. Driver chỉ báo app khi trạng thái ổn định thực sự đổi. [Luồng lọc rung tiếp điểm](diagrams/03_button_irq.md)
- Khi app dùng `poll()` để chờ, driver đăng ký app vào hàng đợi trước khi kiểm tra có thay đổi mới. Mỗi lần đổi trạng thái, driver tăng một bộ đếm phiên bản. `read()` lấy trạng thái kèm phiên bản, nhả khóa rồi mới sao chép byte sang app. Chỉ phiên bản đã gửi thành công được đánh dấu đã đọc. Ví dụ, nếu UP được thả trong lúc đang gửi trạng thái «UP đang nhấn», lần thả vẫn còn chờ app đọc.
- Khi tháo thiết bị khỏi driver, chặn phiên mở mới, báo lỗi cho app đang chờ, đợi ngắt xử lý xong và hủy các lượt kiểm tra còn chờ. Giữ dữ liệu cho đến khi app đóng tay cầm thiết bị (`fd`) cuối cùng. [Giao ước nút](phase0/08_INTERFACE_CONTRACTS.md#uapi-button-v1--locked)

### Driver LCD nhận cả khung hình

Driver gắn với LCD qua SPI theo cấu hình Device Tree. Kiểm tra nguồn và kích thước ảnh trước khi khởi tạo panel và cho app mở thiết bị. Khi app gửi hình, driver kiểm kích thước, sao chép đủ cả khung, rồi gửi lần lượt qua SPI theo giới hạn của bộ điều khiển. Dùng hình thử màu và đánh dấu bốn góc để kiểm màn hình thật. [Giao ước LCD](phase0/08_INTERFACE_CONTRACTS.md#uapi-lcd-v1--locked-semantics-geometry-tbd) · [Luồng LCD](diagrams/05_lcd.md)

### App quyết định thao tác và nội dung hiển thị

- Menu, theo dõi hệ thống, đồng hồ, bấm giờ, đếm ngược và kiểm tra phần cứng dùng chung logic trên Pi và laptop. Pi giao tiếp với driver thật. Bản SDL2 dùng bàn phím và cửa sổ, có ghi rõ số liệu mô phỏng.
- Chỉ bốn phím hướng tự lặp khi giữ. Mặc định chờ **500 ms**, rồi lặp mỗi **33 ms**. Sau khi app bị khựng hoặc đổi màn, app đọc lại trạng thái mới nhất và chờ nhả các phím đang giữ. Trong Hardware Test, giữ **RETURN 2 giây** để thoát.
- Đồng hồ, bấm giờ và đếm ngược vẫn được cập nhật khi bấm phím liên tục. Các khoảng thời gian dùng đồng hồ monotonic, tức bộ đếm thời gian không nhảy theo chỉnh giờ hệ thống. [Luồng ứng dụng](diagrams/06_application.md)

### Khi một phần thay đổi

Đổi chân GPIO thì sửa cấu hình gán chân, còn vị trí bit mà app đọc giữ nguyên. Đổi kích thước ảnh thì rà lại app, giao ước LCD, driver và bài kiểm thử khung hình. Đổi kernel thì build lại module bằng bộ cấu hình và dữ liệu build của đúng kernel đó.
