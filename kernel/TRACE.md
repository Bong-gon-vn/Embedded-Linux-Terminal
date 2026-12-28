# M3 • Giải thích khi bảo vệ

Nguồn theo [commit Raspberry Pi Linux đã kiểm tra](https://github.com/raspberrypi/linux/tree/5eafcb4f0fe5b158f2c91895d337cbe93bc55cdb). Các dòng bên dưới ứng với bản này. Đối chiếu M1 với button_driver.c và M4 với mã nguồn thật khi nhận được.

## Khi nhấn UP

1. DT gán up-gpios cho BCM17. Pinctrl đặt input và pull-up. Trạng thái nghỉ là 1 vật lý, nhấn về GND là 0. Cờ active-low khiến hàm đọc logic trả 1 khi nhấn. Sau khử dội, M1 đưa bit 0 vào snapshot. UP cùng SELECT cho 0x11.
2. Trong drivers/gpio/gpiolib.c, gpiod_get_value_cansleep ở dòng 4283 gọi gpiod_get_raw_value_commit ở 3350 rồi xử lý cờ active-low nếu giá trị không âm. gpio_chip_get_value ở 3323 gọi callback của controller. Không đảo bit lần hai. Không gọi hàm có thể ngủ trong hard IRQ hoặc khi giữ spinlock.
3. drivers/pinctrl/bcm/pinctrl-bcm2835.c có bcm2835_gpio_get ở dòng 337. Trong bank 0, mức GPIO17 ứng với bit 17 của GPLEV0 tại offset 0x34. GPREN0 0x4c và GPFEN0 0x58 cho phép phát hiện cạnh lên và xuống. GPEDS0 0x40 ghi nhận sự kiện. Dùng API GPIO/IRQ của kernel để giữ đúng quyền sở hữu.

## Khi vẽ LCD

1. M5 tạo khung RGB565. M4 chọn lệnh hoặc dữ liệu qua DC và dùng SPI framework. Với reset active-low, giá trị logic 1 kích hoạt reset. Driver phải theo thời gian của module thật.
2. drivers/spi/spi.c có spi_sync ở dòng 4619, __spi_sync ở 4536 và spi_transfer_one_message ở 1596. Tùy trạng thái hàng đợi, SPI core chuyển giao dịch đến callback transfer_one. Chỉ gọi đồng bộ ở nơi được phép ngủ.
3. drivers/spi/spi-bcm2835.c có bcm2835_spi_transfer_one ở 1042. CS offset 0x00 có CPOL bit 3 và CPHA bit 2, cùng bật cho mode 3. FIFO tại 0x04, CLK tại 0x08. Driver chọn hệ số chia chẵn để xung thực phù hợp giới hạn, rồi dùng polling, DMA hoặc IRQ theo điều kiện. Kiểm xung thực bằng logic analyzer. Tránh ghi trực tiếp thanh ghi khi controller đang quản lý.
4. Với khung 320 × 240 × 2 = 153.600 byte và 10 MHz, riêng 1.228.800 bit dữ liệu cần ít nhất 122,88 ms, tối đa lý tưởng khoảng 8,14 khung/giây. Lệnh và khoảng nghỉ làm tốc độ thực thấp hơn. Chiều 240 × 320 có cùng số byte. M4/M5 còn phải thống nhất hướng và offset.

## Vì sao cần đúng bộ build

Image là kernel ARM64. DTB mô tả bo mạch. Hai DTBO bổ sung thiết bị. Kernel chọn driver có chuỗi compatible khớp và gọi probe. Cùng số 6.18.65 vẫn có thể khác cấu hình, release hoặc CRC của symbol. Có thể xem vermagic bằng modinfo, còn tương thích symbol cần Module.symvers và thử bằng kernel đích. Built-in được liên kết vào Image, còn kiểu module được nạp từ .ko.
