# 09 — Team, repository and toolchain

## Phương án B (LOCKED)

| Member | Primary | Independent work | Needs / handoff | Completion evidence |
|---|---|---|---|---|
| M1 | T1 + Button driver T4 | BOM, schematic, pinout, IRQ/debounce/state design, code after gate | hardware spec→M3/M4; UAPI→M5; matching build tree from M3; Pi slot from M2 | wiring photos, validated pinout, button .ko, CLI tests, built-in contribution |
| M2 | T2 + integration | USB OS setup, SSH, backup/rollback, deploy scripts, systemd | gets kernel bundle M3, drivers M1/M4, app M5 | boot logs, release manifest, known-good fallback, integrated demo |
| M3 | T3 kernel/build/DT | freeze version, stock self-build, reproducible tree, overlay | gets pin/compatible specs M1/M4; supplies build context to drivers and image to M2 | uname/custom kernel logs, config/hash, DTB, modules, built-in config evidence |
| M4 | T4 LCD driver | ST7789 datasheet/init/transfer/frame contract and CLI tests | actual wiring M1; build context M3; frame contract M5 | colors/corners/pattern photos, timings, .ko, built-in contribution |
| M5 | T5 app/graphics | SDL2 native build and mock, app modules, graphics and Pi adapter | UAPI from M1/M4; target libc/sysroot from M3/M2 | native demo, ARM64 binary, integration logs, functionality tests |

Q14 PROPOSED giao M2 quản lý Pi, lịch/SSH và stable release. Owner chịu trách nhiệm lỗi thành phần. Tên thành viên, lịch và quyền vẫn TBD. Everyone documents own subsystem and prepares viva. Balance workload by sharing independent test/report review; M5 has significant UI scope, avoid optional game. Owners not actual named assignments yet. Each change to hardware/ABI/version requires affected owners approval.

## Target repository tree (confirmed visual structure; not created)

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
│   ├── overlays/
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
│   ├── progress.md
│   └── report/
├── README.md
├── .gitignore
└── .gitattributes
```

CMakeLists and scripts within existing owning directories are planned implementation additions, not yet present on FigJam tree. Place target manifest and DT overlay under kernel/ or drivers/ after agreement; define path in PR. This documentation package is not a new Git repo; handoff docs may be copied into docs/ after review. No full upstream Linux source, USB disk image, build output, .ko, binaries, generated object files, secrets in Git. Track exact kernel commit/patch and reproducible recipe. Git ignore generated and host-specific files; LF for scripts/kernel source, consistent encoding UTF-8, .gitattributes. Feature branches per task, PR review by affected owners, no force-push main. Small commits, record tests and changes; integration release tag only after checks. Do not use same GitHub account/password among teammates. Use protected main if available.

## Điều phối theo phụ thuộc

M2 thu bằng chứng stock USB boot T03b sau xác nhận Pi và USB riêng ở T03a. M2/M3 dùng khảo sát T04a và log T03b để khóa manifest tại G1. M3 có thể build kernel baseline theo G1. Custom driver/overlay và phần app dùng contract đã duyệt tại G2. M5 chủ động khảo sát host và phần desktop độc lập theo scope đã duyệt. Hẹn lịch Pi trước mỗi lượt dùng thiết bị. [Gate và task](10_TASKS_GATES.md)

## Môi trường theo vai trò (Q04/Q11)

| Owner | Host được hỗ trợ |
|---|---|
| M1 Hardware/Button | Ubuntu WSL2 hoặc Linux Native |
| M2 Boot/Deployment/Integration | Ưu tiên Linux Native |
| M3 Kernel/Build | Ubuntu WSL2 hoặc Linux Native |
| M4 LCD | Ubuntu WSL2 hoặc Linux Native |
| M5 App/Graphics | Windows Native qua MSYS2 UCRT64 GCC, Ubuntu WSL2 hoặc Linux Native theo target |

Dùng build scripts chung và build context Pi do M3 cung cấp. Mỗi compiler/target có build directory và CMake cache riêng. SDL2 qua package manager, C17 + CMake/Ninja cho app.

## Tool matrix

| Tool | Win11 | Linux | Layer | Function | Need |
|---|---|---|---|---|---|
| VS Code | native | native | all | edit/debug source/docs | recommended |
| Git/GitHub | native/web | native/web | all | history, PR, branches | required workflow |
| FigJam | web | web | all | editable architecture | design |
| Markdown/Mermaid | native/web | native/web | all | textual docs/graphs, AI readable | required docs |
| EasyEDA Web | web | web | 1 | schematic, wiring reference | recommended |
| KiCad | native | native | 1 | alternative schematic | optional |
| Multimeter/logic analyzer | hardware | hardware | 1,4 | verify signals/power/timing | if available |
| Raspberry Pi Imager | native | native | 2 | flash target USB OS image | P0 |
| GParted | Linux native/live | native | 2 | inspect/manage partitions (destructive operations caution) | as needed |
| SSH/SCP | native | native | 2–5 | remote shell, transfer artifacts | P0 |
| dnsmasq | native Linux preferred | native | 2 | DHCP/DNS/TFTP options | DEFERRED |
| TFTP server | native Linux preferred | native | 2 | serve boot files | DEFERRED |
| NFS server | native Linux preferred | native | 2 | remote root filesystem | DEFERRED |
| GCC / binutils | WSL or native app compiler | native | 3–5 | compile/assemble/link | P0 |
| ARM cross compiler | WSL2 | native | 3–5 | host x86→target arm64 | P0 |
| GNU Make | WSL2 | native | 3–5 | execute Makefile rules | P0 |
| Kconfig/Kbuild | WSL2 kernel tree | Linux kernel tree | 3,4 | config and kernel/module build rules | P0 |
| DTC | WSL2 | native | 2–4 | DTS→DTB/DTBO | P0 |
| CMake | native | native | 5 | generate app build rules | P0 |
| Ninja | native | native | 5 | rule executor cho CMake | app baseline |
| SDL2 | native | native | 5 | window, texture, keyboard mock | P0 desktop |
| GDB | native/WSL | native | 5 | app debugging | recommended |
| insmod/modprobe/rmmod | on target Pi | on target Pi | 4 | load/unload modules | P0 |
| dmesg/lsmod/modinfo/uname/pinctrl | on target Pi | on target Pi | 2–4 | inspect kernel/driver state | P0 |
| systemd/journalctl | on target Pi | on target Pi | 2,5 | service and logs | P1 |

Linux Native phù hợp cho các tác vụ trực tiếp với USB. WSL2 phù hợp cho build. Desktop Windows dùng MSYS2 UCRT64 GCC, desktop Linux dùng native GCC. Pi dùng ARM64 GCC cross-compiler và sysroot từ OS đã khóa. Không trộn compiler, cache hay thư viện host vào target.
