# Luồng build và tích hợp driver

## Khóa đầu vào và build kernel

```mermaid
flowchart TB
  SURVEY["T04a khảo sát và log stock USB boot T03b"] --> G1["T04b / G1 khóa môi trường"]
  G1 --> SRC["Chốt commit Raspberry Pi Linux"]
  G1 --> TOOL["Chốt aarch64-linux-gnu toolchain<br/>Linux hoặc WSL2"]
  SRC --> CFG["ARCH=arm64<br/>bcm2711_defconfig và config đã rà"]
  CFG --> KB["Kbuild / GNU Make"]
  TOOL --> KB
  KB --> IMG["Image, module tree và kernel release"]
  KB --> DTS["DTC từ board DTS tạo DTB"]
  KB --> CTX["Build context cho module ngoài cây<br/>headers và Module.symvers"]
  IMG --> PKG["Manifest cho bộ boot đồng bộ"]
  DTS --> PKG
  PKG --> BOOT["M2 sao lưu và thử boot bản đúng release trên USB"]
```

## Kiểm thử module rồi tích hợp built-in

```mermaid
flowchart TB
  G2["G2 chốt binding Device Tree và giao ước driver"] --> DTBO["Build DTBO theo binding đã duyệt"]
  G2 --> S["Mã Button Driver và LCD Driver"]
  CTX["Build context đúng kernel release"] --> S
  S --> KO["Build hai module .ko bằng Kbuild"]
  BOOT["Kernel cùng release đã boot được"] --> TEST["Nạp module, kiểm probe và thử CLI"]
  DTBO --> TEST
  KO --> TEST
  TEST --> OK{"Cả hai module đạt?"}
  OK -->|Chưa| FIX["Owner sửa, build và thử lại"] --> KO
  OK -->|Đạt| PATCH["Tích hợp vào kernel tree<br/>Kconfig và Kbuild, chọn =y"]
  PATCH --> NEW["Build Image, DT và module đồng bộ"]
  NEW --> RUN["Triển khai, reboot và kiểm lại"]
  RUN --> PASS{"Bản built-in đạt?"}
  PASS -->|Đạt| REL["Bản nâng cao và bằng chứng báo cáo"]
  PASS -->|Chưa| BACK["Quay lại bản .ko đã chạy tốt"]
```
