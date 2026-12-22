# Các mốc nghiệm thu

## Chuẩn bị và chốt nền tảng

```mermaid
flowchart TB
  G0["G0 đã duyệt phạm vi và kiến trúc"]
  G0 --> HW["T01/T02 khảo sát phần cứng, sơ đồ và pinout"]
  G0 --> PRE["T03a xác nhận quyền, đúng USB và backup"]
  G0 --> ENV["T04a đối chiếu nguồn kernel và toolchain ứng viên"]
  PRE --> STOCK["T03b đã xác minh stock USB boot và SSH Ethernet"]
  ENV --> STOCK
  STOCK --> LOCK["T04b đối chiếu bằng chứng và chốt manifest"]
  ENV --> LOCK
  LOCK --> G1["G1 khóa phiên bản và môi trường"]
  G1 --> C["T05 rà UAPI, pinout, geometry, DT và backend"]
  HW --> C
  REQ["Q01 đã xác nhận phạm vi dùng API kernel"] --> C
  C --> G2["G2 duyệt giao ước giữa các thành phần"]
  G1 --> KB["T06 build kernel baseline và xuất build context"]
  KB --> DEPLOY["T07 boot kernel tự build và kiểm rollback"]
  STOCK --> DEPLOY
  DEPLOY --> G3["G3 nền tảng target"]
```

## Thử thành phần và tích hợp

```mermaid
flowchart TB
  G23["G2 đã duyệt giao ước<br/>G3 đã kiểm nền tảng trên target"] --> K["T09/T10/T11 driver nút, driver LCD và overlay<br/>build bằng context T06"]
  K --> MOD["T12/T13 thử từng module độc lập<br/>với phần cứng đã kiểm"]
  MOD --> G4{"G4 hai module đạt?"}
  G4 -->|Chưa| FIX["Owner sửa rồi thử lại"] --> MOD
  DESK["T08/T14 nhánh desktop có thể làm song song<br/>hoàn thiện SDL2 theo giao ước G2"] --> PI["T15 Pi backend và app ARM64<br/>dùng môi trường G1"]
  PI --> COM["T16 tích hợp trên Pi và chạy tay"]
  G4 -->|Đạt| COM
  G4 -->|Đạt| IN["T17 chuẩn bị built-in"]
  COM --> G5{"G5 bản demo chính ổn định?"}
  G5 -->|Chưa| RET["Owner sửa, giữ bộ rollback"] --> COM
  G5 -->|Đạt| ADV["T18/T19 built-in, systemd và kiểm thử hồi quy"]
  IN --> ADV
  ADV --> G6{"G6 bản nâng cao đạt?"}
  G6 -->|Đạt| G7["T20 / G7 chốt bản, báo cáo và demo"]
  G6 -->|Chưa| BACK["Dùng bản module ổn định và ghi giới hạn"] --> G7
```

T22/T23 như cập nhật một phần màn hình và game chỉ cân nhắc sau khi bản chính ổn định.
