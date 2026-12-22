# Luồng gửi khung hình ra LCD

## Ứng dụng chuẩn bị khung hình

```mermaid
flowchart TB
  UI["Trạng thái màn hình"] --> DRAW["Hàm vẽ và font bitmap"]
  DRAW --> FB["Framebuffer RGB565 u16 trong RAM<br/>khổ dự kiến 320×240"]
  FB --> SDL["Desktop dùng texture SDL2<br/>chuyển theo thứ tự byte của host"]
  FB --> PI["Pi backend xếp ảnh theo hàng<br/>byte cao trước, 153.600 byte nếu 320×240"]
  PI --> WR["write vào device file LCD"]
```

## Driver kiểm tra và gửi ảnh qua SPI

```mermaid
flowchart TB
  DT["Overlay elt,st7789<br/>reg, mode, tốc độ SPI và DC/RST/BL"] --> PROBE["Probe, reset và init panel<br/>chỉ tạo device node khi sẵn sàng"]
  PROBE --> VFS["VFS chuyển write đến LCD Driver"]
  VFS --> Z{"count bằng 0?"}
  Z -->|Có| NO["Trả 0 và không phát SPI"]
  Z -->|Không| OK{"Thiết bị online và đủ byte?"}
  OK -->|Không| ERR["Trả errno âm"]
  OK -->|Có| COPY["Sao chép cả khung từ app<br/>copy lỗi thì không phát SPI"]
  COPY --> L["Dùng mutex để gửi từng khung theo thứ tự"]
  L --> W["CASET/RASET đặt vùng vẽ<br/>RAMWR bắt đầu ghi, DC chuyển sang DATA"]
  W --> C["Chia theo giới hạn transfer/message<br/>giữ đúng quy tắc CS của panel"]
  C --> S["spi_sync với spi_message/spi_transfer"]
  S --> CTR["SPI controller điều khiển<br/>CLK, CS, FIFO và IRQ/DMA nếu dùng"]
  CTR --> HW["MOSI/SCLK/CS tới ST7789<br/>DC/RST đi qua GPIO"]
  HW --> LCD["ST7789 ghi GRAM và quét pixel"]
  CTR --> Q{"Truyền thành công?"}
  Q -->|Có| DONE["Trả đủ số byte của khung"]
  Q -->|Không| ERR
```

Nếu ghi lỗi, app ghi log, đồng bộ lại và chỉ gửi lại cả khung khi đã phục hồi an toàn.
