# 01 — Kiến trúc và đồ thị phụ thuộc

Xem sơ đồ [Mermaid](15_DIAGRAMS.md), bản `.mmd` trong [diagrams](../diagrams/). Năm tầng là cách chia trách nhiệm học tập, không phải mô hình OSI hay năm tiến trình chạy nối tiếp. T4 nằm **bên trong kernel space của T3**. T2 là luồng boot/deploy, không tham gia syscall nút/LCD khi đã chạy. Hardware, boot, kernel, driver, app liên kết chéo. Host laptop là môi trường ngoài Pi, không phải tầng 6. Rootfs có user-space programs, thư viện, config và module files; /proc /sys /dev là filesystem/giao diện được mount hoặc tạo khi chạy. `/root` chỉ là home của root, không phải root filesystem `/`.

## Ba bình diện

| Bình diện | Thành phần | Dữ liệu đi qua | Kết thúc |
|---|---|---|---|
| Startup | Power/ROM/EEPROM/firmware → kernel/DT → rootfs → PID1 → driver readiness → service | boot images, config, DTB, kernel cmdline, root= | App process |
| Runtime | Buttons → SoC → IRQ/GPIO → custom driver → syscall → App → graphics → LCD driver → SPI → LCD | điện áp, IRQ, u8 state, frame bytes, SPI symbols | ánh sáng pixel / hành động app |
| Development | repo/source/config/toolchain → native/cross build → deploy → test → PR | source/patch, Image/DTB/.ko, app executable, manifest, logs | release + rollback |

## Sơ đồ thành phần theo IO

| ID/khối | Tầng | Input | Xử lý/trách nhiệm | Output | Kết nối/owner |
|---|---|---|---|---|---|
| H1 Pi power | 1 | nguồn 5V đúng chuẩn | cung cấp rail, GND | nguồn Pi/ngoại vi phù hợp | M1 |
| H2 switches | 1 | lực nhấn/thả | đóng/mở với pull-up | logical active-low đã khóa, GPIO cụ thể TBD | H3/M1 |
| H3 GPIO controller | 1 | pin signal, control registers | input read, pinmux/pull, edge detect | GPLEV, IRQ event | K3/M1 |
| H4 Cortex-A72/IRQ | 1 | machine code, IRQ controller | exception, execute code | xử lý kernel | K3 |
| H5 SPI controller | 1 | MMIO settings, FIFO/DMA | shift bits, clock, CS | MOSI/SCLK/CS | LCD |
| H6 TFT | 1 | SPI commands/data, DC/RST, power | ST7789 internal GRAM, scanning | pixel colors | M4 |
| H7 storage/network | 1 | USB/Ethernet | sector/network I/O | boot/root data | B/K |
| B1 Boot ROM | 2 (physical H) | power/reset | đọc EEPROM bootloader | bootloader starts | B2 |
| B2 EEPROM | 2 | BOOT_ORDER | tìm boot media USB/LAN | firmware load | B3/M2 |
| B3 boot partition | 2 | firmware/config/image/DT | load image, resolve overlays | kernel entry + DTB + cmdline | K1 |
| B4 rootfs | 2/3 | kernel root= and storage driver | mount ext4/NFS | `/` + /lib/modules, usr libs | PID1 |
| B5 systemd/udev | 2/user space | init and device events | mount, service, permissions | app process and /dev ready | M2 |
| K1 build artifacts | 3 | source, .config, compiler | Kbuild | Image, modules, DTBs, headers, symvers | M3→M2/M1/M4 |
| K2 OF/DT | 3 | resolved tree | platform/SPI matching, properties | descriptors, devices, IRQ resources | D1,D2 |
| K3 GPIO/IRQ core | 3 | descriptors and interrupt requests | GPIO/pinctrl/irqchip → register access; dispatch | logical pin values/IRQ callbacks | D1/H3 |
| K4 SPI core/controller | 3 | spi_device/messages/transfers | scheduling, controller-specific transfer | wire data, status | D2/H5 |
| K5 VFS/cdev | 3 | fd, syscall | file_operations dispatch, user copy | return byte count/error/readiness | D1,D2,A4 |
| K6 proc/sys/clock/fs APIs | 3 | scheduler/memory/thermal data | report metrics and time | user-facing values | A2 |
| D1 Button driver | 4 | descriptors + edges, open/read/poll | debounce, stable u8, generation, wait queue | snapshot and readiness | M1→A4 |
| D2 ST7789 driver | 4 | spi_device/DT, write 153600 B provisional | reset/init/window/chunk/transfer | SPI commands/data, write status | M4→A4 |
| A1 input policy | 5 | state snapshots + monotonic time | press/hold/repeat/resync | actions | A2 |
| A2 app modules | 5 | actions, metrics/time | state machine, menu/timer/test | draw commands/state | A3 |
| A3 graphics | 5 | draw commands, fonts | clip and rasterize | canonical RGB565 buffer | A4 or A5 |
| A4 Pi backend | 5 | wait/present/time/metrics calls | fd, poll/read, serialize bytes, write, system APIs | state/metrics/status and output frame | K5/K6 |
| A5 SDL2 backend | 5 | keyboard/window events | translate to six-button state; SDL texture/render | desktop visual output, simulated state | Host |
| Dev | outside | repo, target contract | host build/tests, scripts, PR | artifacts, release manifest | M2 |

Stock USB boot T03b trong luồng development xác minh nền tảng OS trước G1/G2, sau xác nhận Pi và USB riêng. Startup ở bảng trên mô tả hệ thống hoàn chỉnh. Các bước probe custom driver và chạy app thuộc các mốc tích hợp sau. [Gate và phụ thuộc](10_TASKS_GATES.md)

Q09 khóa UAPI. Q10 khóa hai overlay `elt,buttons` và `elt,st7789`. G2 chốt pinout, framebuffer geometry và binding chi tiết. App non-root qua group `elt` với udev `0660`. [Contract](08_INTERFACE_CONTRACTS.md)

## Cross-layer contracts

- Hardware→DT/drivers: BCM and header pin map, voltage, polarity, pinmux, SPI bus/CS/mode/speed, reset/DC/BL, datasheet. Must freeze after validation.
- Boot↔kernel: kernel image, matching DTB/DTBO, module tree release, boot config/cmdline and rootfs. Boot loads kernel; kernel mounts rootfs (possibly initramfs intermediary). Firmware files remain vendor-provided.
- Kernel→drivers: exact commit/config/architecture/compiler/build tree/generated headers/Module.symvers/release. External .ko uses target kernel tree not host kernel headers.
- DT→drivers: matching compatible string and descriptor names, SPI child reg CS and pinctrl. Exclusive ownership; disable conflicting spidev/stock driver at chosen chip select. Never bind duplicate driver.
- Drivers→app: versioned UAPI (read/poll/write, bitmask, frame order, error semantics), device readiness/permissions. App never reads raw MMIO.
- Kernel→app: syscalls, VFS, /proc and /sys, time. System monitor bypasses custom button/LCD for metrics but still uses LCD driver for presentation.
- App→deployment: ARM64 executable, target runtime dependencies, service working dir/args, graceful stop, retry/error policy. Desktop binary not deployable on Pi.
- User→app: physical button actions; app→user pixel output closes interaction loop. SDL backend simulates same contract, not hardware timing/IRQ or kernel ABI.

## Independence and substitution

Hardware can be wired after pin validation, driver source developed against exact tree without Pi, app uses SDL/mock, boot owner prepares stock OS before drivers, kernel owner builds baseline before source drivers ready. Test hardware requires Pi. Change debounce inside D1 does not change app interface; change SPI chunking inside D2 does not change full-frame contract. Changing pin mapping changes hardware + DT, not app; changing resolution/pixel format may affect app graphics, UAPI, driver, test frames; change must coordinate. Change kernel requires rebuild all custom modules; change rootfs/ABI may need app rebuild; USB→network boot changes deployment/root mount, not application semantics. No architecture swap solely for optimization without ADR.

## Diagrams vs reality

FigJam section visual nesting, Mermaid sources are editable descriptions. Cross reference IO1: VFS/user-driver interface; DT1: boot DTB→kernel resolved tree; SYS1: metrics→app. The old boot diagram shows `kernel7l.img`, historical ARM32 teaching example; new ARM64 image `kernel8.img` or explicitly configured custom name. Device tree base from Pi firmware/kernel; overlay self-authored and compiled, applied by firmware. No implication that all driver code resides on FAT partition or systemd runs inside kernel. The diagram itself is not code or a validated wiring plan.
