# Kiểm thử và bằng chứng M3

Đầu vào G1 và mapping G2 đã được người phụ trách xác nhận. Bản thử trước đây dùng Debian và release trial1. Không dùng log trial1 để nghiệm thu v1. Kiểm ngoại tuyến chạy tách biệt với kiểm bo mạch.

| ID | Việc làm và bằng chứng đạt | Trạng thái v1 khi đóng gói |
|---|---|---|
| K01 | Build Image, DTB, modules và SDK. So manifest, config, hash, release và kết quả build module mẫu | Đạt trên máy build Ubuntu ngày 23/12/2026 theo log T06. SDK cùng bản, 1.925 module, hai gói đúng SHA-256 |
| K02 | Host thứ hai kiểm SDK, tái lập build, so sánh bằng `compare.sh`, thử cùng driver | Chưa chạy |
| BT03/04 | M2/M3 boot USB custom, kiểm release, USB và mount rồi M2 quay lại USB đã biết tốt | Chưa chạy |
| K03 | `overlay.sh` kiểm DT với libfdt, sau đó kiểm trên Pi rằng chỉ một chủ sở hữu CE0, pinmux, IRQ và hai driver bind đúng | Đã biên dịch và ghép hai thứ tự trên DTB Pi 4B trong môi trường thử. Đã tạo gói overlay v1. Chờ kiểm bo thật |
| K04 | Kiểm ELF, vermagic, alias và CRC của hai module, kiểm loader đúng bản, kiểm từ chối bản sai có kiểm soát. Không ép nạp | Nút v1 khớp vermagic và 31/31 CRC. Module M4 đã nhận là bản stock. Chờ module M4 cho v1 và thử nạp trên Pi |
| B/L, I01 | M1/M4 chạy riêng, dừng app trước khi thử. Ghi đủ 6 nút, tổ hợp, màu, 4 góc, ghi 0 byte không SPI, thử UP trên menu | Chưa chạy |
| I04/05 | Cold boot bản built-in, không nạp hai .ko dự án. Kiểm cờ =y và lặp ca chức năng, đối chiếu UAPI | Chưa chạy |

## Trên Pi của nhóm

Ở thư mục bundle đã giải nén trên Pi. Đặt `rel` theo manifest độc lập trước khi đối chiếu. M2 phụ trách triển khai và nạp module đúng release.

~~~bash
rel=6.18.65-v8-elt-m3-v1
bash meta/check-pi.sh "$rel" boot
~~~

Từ **bộ driver** cùng release, thay tên .ko theo tệp thực tế nếu cần. Chạy bước đầu trước nạp. Chạy bước sau khi M2 đã nạp cả hai.

~~~bash
bash meta/check-ko.sh "$rel" ko/button_driver.ko ko/project_lcd.ko
bash meta/check-pi.sh "$rel" module
~~~

Từ bộ built-in sau cold boot chạy `bash meta/check-pi.sh 6.18.65-v8-elt-m3-v1-builtin builtin`. Quan sát GPIO bằng gpioinfo nếu có. Đối chiếu `dmesg` và cây DT đang hoạt động. Thử lại ảnh màu, giữ và thả nút, chạy app thủ công rồi kiểm service với M2. Kiểm trạng thái file và binding không thay thế kiểm tra điện hoặc chức năng.

## Phiếu ghi từng ca

Ghi ID, ngày giờ, người thử, máy/bo, OS, commit Linux, hash cấu hình, toolchain, kernelrelease, hash driver, thao tác, kỳ vọng, kết quả thực, PASS/FAIL/BLOCKED/NOT RUN, đường dẫn log, người xử lý và lần thử lại. Xem [kế hoạch nhóm](../../docs/phase0/11_TEST_PLAN.md).
