# Quy định chỉnh sửa Figma / FigJam — Nhúng Pi

**Project:** Embedded Linux Multi-function Terminal  
**Thiết bị:** Raspberry Pi 4 Model B  
**Cập nhật:** 12/12/2026

## 1. Đường dẫn làm việc chính thức

- FigJam board: https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled
- File key: `hUv5RRHA01jwpQ5fcvIvbK`
- Sơ đồ Boot Architecture: https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled?node-id=65-614
- Node ID của khung nền sơ đồ Boot: `65:614`.
- Đường dẫn ban đầu của người dùng chứa node `51:855`: đây là hình chữ nhật nền lớn của board, không phải khung riêng của sơ đồ Boot.

**Luôn chỉnh sửa trên FigJam board này**, trừ khi người dùng chỉ định đường dẫn khác. Không tự tạo file mới. Không nhầm `/board/` (FigJam) với `/design/` (Figma Design).

File Design từng tạo nhầm (`5QJn3EL1yQ1oEjSejzVQ0K`) không phải nơi làm việc chính thức. Không tiếp tục chỉnh sửa hoặc tự ý xóa file này.

## 2. Quy ước hình dạng và màu sắc đã chốt

- Dùng **Square** (`shapeType = "SQUARE"` trong FigJam), tức hình chữ nhật góc vuông, không bo góc. Không ép chiều rộng bằng chiều cao.
- Dùng màu **viền** để phân loại mức độ can thiệp vào hệ thống:

| Màu | HEX | Ý nghĩa | Ví dụ |
|---|---|---|---|
| Vàng | `#FACC15` | Tự làm, tự phát triển hoặc tự biên dịch | Custom kernel, driver tự viết, application |
| Aqua | `#22D3C5` | Cấu hình hoặc tùy chỉnh thành phần có sẵn | EEPROM Bootloader, BOOT_ORDER, config.txt, Device Tree |
| Xám | `#858991` | Sử dụng nguyên bản, không chỉnh sửa | Boot ROM, boot firmware có sẵn, Raspberry Pi OS làm nền |

Màu HEX trên là bảng màu đang áp dụng cho sơ đồ Boot. Không dùng các màu này để biểu thị tiến độ hoàn thành. Nếu một thành phần có nhiều mức can thiệp, tách thành các khối con rõ nghĩa.

## 3. Bố cục và nội dung

- Khi chuyển sơ đồ từ ChatGPT sang FigJam, giữ bố cục, thứ tự, nội dung, các khung bao và quan hệ lồng nhau giống sơ đồ gốc nhất có thể.
- Sử dụng đối tượng FigJam chỉnh sửa được (shape, text, connector hoặc mũi tên), không biến cả sơ đồ thành ảnh tĩnh.
- Giữ nền tối và độ tương phản dễ đọc theo sơ đồ Boot hiện tại. Các khung bao cấu trúc có thể dùng viền xám trung tính.
- Các sơ đồ lớn phải giúp nhìn được toàn cảnh hệ thống, vị trí từng tầng, thành phần nào phụ thuộc thành phần nào.
- Giữ tên kỹ thuật, tên file, đường dẫn và thông số chính xác; không tự chốt thông số chưa được xác nhận.
- Nếu có nhiều lựa chọn kiến trúc ảnh hưởng lớn đến project, trao đổi trước khi thay đổi.

## 4. Quy trình chỉnh sửa an toàn

1. Xác nhận đúng file key và đúng loại editor (FigJam).
2. Đọc các đối tượng hiện có và xác định chính xác phạm vi cần chỉnh sửa theo node ID.
3. Khi thêm sơ đồ, chọn vùng trống cạnh khu vực liên quan; tránh đè lên các sơ đồ cũ. Bỏ qua hình nền khổng lồ khi xác định vùng trống.
4. Khi sửa sơ đồ có sẵn, chỉnh trực tiếp các đối tượng liên quan; giữ vị trí, kích thước, nội dung và màu sắc ngoài phạm vi yêu cầu.
5. Không tự ý xóa, di chuyển hoặc thay đổi nội dung ngoài phạm vi yêu cầu. Không tạo bản sao nếu chỉ được yêu cầu sửa bản hiện có.
6. Kiểm tra các node đã sửa, hình dạng, màu viền, bố cục, chữ bị cắt hoặc chồng lấn. Kiểm tra ảnh render nếu công cụ hỗ trợ.
7. Trả đường dẫn trực tiếp tới sơ đồ, mô tả thay đổi, nêu rõ những gì chưa kiểm tra hoặc quyết định chưa được người dùng xác nhận.

## 5. Trạng thái sơ đồ Boot hiện tại

- Vị trí khung nền khi tạo: x = 2800, y = 1870; kích thước 720 × 1640.
- Tổng cộng 29 đối tượng, trong đó 17 shape đã chuyển sang `SQUARE`, 12 đối tượng text giữ nguyên.
- Sơ đồ dùng các shape và text đặt lồng nhau về mặt thị giác; không giả định tất cả là con của khung nền trong cây đối tượng FigJam.
- Thiết bị mục tiêu là Pi 4 Model B, không phải Pi 5.
- Sử dụng bootloader mặc định của Pi, không mặc định thêm U-Boot.
- Kernel image thực tế phụ thuộc kiến trúc ARM32/ARM64; tên `kernel_custom.img` là ví dụ, không phải tên đã xác nhận trên thiết bị.
- Chưa xác nhận trực quan bằng ảnh render sau lần đổi Square.

## 6. Chỉ dẫn ngắn dành cho AI ở các cuộc trò chuyện sau

> Đọc FIGMA_GUIDELINES.md trước khi chỉnh sửa FigJam của project Nhúng Pi. Dùng board chính thức đã ghi trong file, không tạo Figma Design mới. Dùng Square góc vuông, viền vàng cho phần tự làm/tự biên dịch, aqua cho phần cấu hình tùy chỉnh, xám cho phần dùng nguyên bản. Giữ bố cục trực quan như sơ đồ trong chat và các đối tượng phải chỉnh sửa được. Không tác động tới những sơ đồ ngoài phạm vi yêu cầu. Kiểm tra kết quả và trả link node trực tiếp.

## 7. Quy ước sơ đồ Repository (cây thư mục)

- Sơ đồ chính thức: https://www.figma.com/board/hUv5RRHA01jwpQ5fcvIvbK/Untitled?node-id=70-969
- Section ID: `70:969`; root node: `70:970` (`Embedded-Linux-Terminal/`).
- Dùng cây phân nhánh từ trên xuống, thụt sang phải theo cấp thư mục, giống mẫu người dùng gửi. Mỗi file hoặc thư mục là một khung `SQUARE` độc lập, nền tối, chữ sáng, có thể chỉnh sửa.
- Root dùng nền cam đỏ `#E9502E`, viền trắng; các nhánh chính có màu riêng: hardware `#EBC65A`, boot `#AE83ED`, kernel `#569CF5`, drivers `#55C8F0`, application `#68D38C`, các nhánh dùng chung `#AAB0BA`. File dùng viền xám `#AAB0BA`. Đường nối lấy màu của khối cha; đường từ root màu cam đỏ.
- Bảng màu repository biểu thị nhóm thư mục, **không** biểu thị mức độ tự làm/cấu hình/nguyên bản; không áp dụng nhầm bảng màu Boot cho cây repository.
- Dùng connector FigJam dạng `ELBOWED`, không có đầu mũi tên, gắn trực tiếp từ đáy khung cha đến cạnh trái khung con. Giữ khoảng cách nhất quán, tránh đường chồng lên chữ hoặc khung. Giữ nhánh con liền nhau theo thứ tự nguồn.
- Thư mục có dấu `/` ở cuối; file giữ nguyên tên, phần mở rộng, chữ hoa/thường và dấu chấm đầu tên. Có thể giữ đường dẫn rút gọn như `platform/pi/` nếu nguồn trình bày như vậy; không tự thêm cấp hoặc file chưa được xác nhận.
- Dùng ảnh cây thư mục đầy đủ làm nguồn nội dung; ảnh sơ đồ khung chỉ là mẫu trình bày. Không sao chép nhánh minh họa không thuộc cấu trúc thật.
- Khi sửa repository, đọc section và các node hiện có trước; xác định theo đường dẫn đầy đủ (không chỉ tên cuối), sửa đúng khung và connector, giữ nhánh không liên quan nguyên trạng. Nếu thêm/xóa/đổi tên thư mục, cập nhật đường nối và bố cục tương ứng. Không tự sửa repository Git thật khi chỉ được yêu cầu sửa sơ đồ.
- Sau khi sửa, xác minh số node, quan hệ cha-con, tên đường dẫn, màu và bố cục; trả link trực tiếp đến section. Kiểm tra render nếu khả dụng.

### Cấu trúc tham chiếu hiện tại

```text
Embedded-Linux-Terminal/
├── hardware/
│   ├── schematic/
│   ├── pinout.md
│   ├── bom.md
│   └── datasheets.md
├── boot/
│   ├── boot-guide.md
│   ├── config/
│   ├── network/
│   └── deploy/
├── kernel/
│   ├── configs/
│   ├── patches/
│   ├── build/
│   └── kernel-version.md
├── drivers/
│   ├── buttons/
│   ├── st7789/
│   ├── Kconfig
│   └── Makefile
├── application/
│   ├── core/
│   ├── graphics/
│   ├── apps/
│   ├── platform/pi/
│   └── platform/desktop/
├── interfaces/
│   ├── buttons.md
│   ├── display.md
│   └── hardware.md
├── tests/
│   ├── hardware/
│   ├── drivers/
│   └── integration/
├── docs/
│   ├── architecture.md
│   ├── hardware_info.md
│   ├── software.md
│   ├── progress.md
│   └── report/
├── README.md
├── .gitignore
└── .gitattributes
```

Trạng thái: 42 khung, 41 connector và 1 section; cấu trúc lấy từ ảnh người dùng, không phải kết quả kiểm tra Git thực tế. Chưa xác nhận trực quan bằng ảnh render.
