# Luồng truy vết tới thanh ghi

## GPIO và nút bấm

```mermaid
flowchart TB
  DT["Device Tree: phandle và flags"] --> DESC["API gpiod_get / gpiod_get_value"]
  DESC --> GL["Callback gpiolib / gpiochip"]
  GL --> PC["Driver pinctrl/GPIO của BCM2711"]
  PC --> MM["Đọc và ghi MMIO qua readl / writel"]
  MM --> FSEL["GPFSEL: 3 bit mỗi GPIO<br/>ví dụ BCM17 ở GPFSEL1, dịch 21 bit"]
  MM --> LEV["GPLEV0 bit 17: mức tín hiệu vật lý"]
  MM --> EDGE["GPREN / GPFEN / GPEDS<br/>phát hiện cạnh và đọc trạng thái"]
  LEV --> INV["Đổi mức active-low thành trạng thái logic"]
  INV --> STATE["Bit 0 của trạng thái u8 là UP"]
  EDGE --> IRQ["irqchip → generic IRQ → IRQ handler"]
  IRQ --> WORK["delayed work lọc rung rồi đọc GPIO"]
  WORK --> INV
  STATE --> WAKE["Cập nhật generation và đánh thức wait queue<br/>app nhận qua poll/read"]
```

## SPI và màn hình

```mermaid
flowchart TB
  PIX["Ví dụ màu đỏ RGB565: F800 → F8 00"] --> WR["write gửi ảnh và lệnh ST7789"]
  WR --> MSG["spi_message / spi_transfer"]
  MSG --> D["Driver SPI controller được gắn theo Device Tree"]
  D --> REG["MMIO: thanh ghi điều khiển, trạng thái, CLK và FIFO"]
  REG --> SHIFT["Chia clock và dịch bit<br/>đối chiếu cách dùng IRQ/DMA với mã nguồn"]
  SHIFT --> WIRE["Bit MOSI, xung SCLK và CS"]
  WR --> DC["Dùng gpiod điều khiển DC/RST"]
  WIRE --> LCD["ST7789 ghi GRAM và quét pixel"]
  DC --> LCD
```

Đây là bản đồ để đọc mã nguồn và datasheet BCM2711. Nhóm dùng driver controller hiện có để truy cập thanh ghi. ARM64 không đổi độ rộng thanh ghi ngoại vi.
