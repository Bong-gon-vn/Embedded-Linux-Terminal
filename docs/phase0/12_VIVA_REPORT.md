# 12 — Viva, learning map and report

Goal: each member can trace own feature from external API to actual source files, register/bit and electrical behavior. Do not need reimplement every framework. Verify exact symbols/files against pinned kernel, avoid claiming implementation details not inspected. References include teacher summaries 2.1–2.5 and official docs.

| Topic | Expected explanation | Evidence to prepare |
|---|---|---|
| Boot chain | ROM vs EEPROM vs firmware; BOOT_ORDER; FAT/ext4; config.txt/cmdline; DT; ARM64 image; kernel mounts root; PID1 | boot diagram, boot files, findmnt/uname |
| USB vs network boot | DHCP/TFTP boot stage vs NFS runtime filesystem, combinations, server availability | sơ đồ tham khảo, Q15 DEFERRED |
| ARM64 | ABI pointer/long, register width vs peripheral regs, support and ecosystem sources; not claim magic SPI speed | ADR-02, official support docs |
| Cross compiler | host/target, native vs cross, WSL2 not ARM, ELF arch and target libs | compiler version, file output, manifest |
| Kconfig/Kbuild/DTC/CMake | config n/m/y, make rules, DT data binary not code, CMake app generator | .config/Kbuild tree, DTS and DTB |
| Kernel module vs built-in | module init/exit, dynamic load/probe, =y kernel link, dependencies, vermagic/symvers, user/kernel | lsmod/modinfo/dmesg/config |
| Char device | major/minor dev_t, cdev, class/device, udev/devtmpfs, fd, fops dispatch, read/write/poll, user copy | trace syscalls and source |
| DT matching | compatible→platform/spi driver; GPIO phandle/flags; reg CS; resource ownership | resolved DT, probe logs |
| GPIO electrical | pull-up active-low, BCM vs header pin, switch bounce, GPIO 3.3V, logical inversion | wiring photo, signal diagram |
| GPIO registers | GPFSEL pin function (3 bits/pin), GPLEV bit, GPSET/GPCLR, edge enable/event detect and clear semantics, pull-up BCM2711 | datasheet offsets/bit examples, pinned controller source |
| MMIO | bus physical vs CPU physical vs virtual, ioremap/readl/writel, barriers, ownership, volatile not lock | diagram and code path in existing controller, don't poke live owned regs |
| IRQ | GPIO edge detection→irqchip→interrupt controller→exception/kernel dispatch→ISR, context restrictions, deferred work | IRQ path and latency reasoning |
| Debounce | raw waveform multiple edges, reschedule delayed work, stable state, both edges, no busy wait | B04 evidence, explain 20 ms mặc định và lý do nếu tinh chỉnh |
| State + notify | snapshot u8, per-open generation, wait queue, poll readiness, read copy and ack, coalescing vs FIFO | B06/B07 tests, explain race |
| Hold/repeat | no additional IRQ on held level; app monotonic deadlines, screen-specific policy, no stale backlog | stopwatch/menu demo |
| SPI | hardware vs bit-bang; controller registers and clock divider, FIFO, CPOL/CPHA, CS, DC/RST; framework and controller source; IRQ/DMA conditional | schematic + logic capture if available |
| ST7789 | reset/init, sleep out, COLMOD, MADCTL, CASET/RASET/RAMWR, GRAM, scan, RGB565 and wire endian | frame examples + physical color/corner tests |
| Throughput | 1,228,800 bits/frame, 32MHz example 38.4ms ideal, actual transfer overhead | measured ms/frame; note full frame vs partial |
| Application | user/kernel separation, portable core, two backends, event loop, no direct MMIO | SDL and Pi demo, interface document |
| Metrics/time | proc/sys sources, deltas, CLOCK_MONOTONIC vs REALTIME, Pi4 no battery RTC | system monitor and timer test |
| Concurrency | IRQ/process contexts, lock vs mutex, no user copy under spinlock, removal/open fd lifetime | source review and error tests |

## Source trace assignment

M1 trace `drivers/pinctrl/bcm/` actual GPIO/pinctrl controller (file/version verify), gpiolib and IRQ subsystem, `drivers/input/keyboard/gpio_keys.c` as educational debounce reference (not substitute for custom driver). M4 trace `drivers/spi/spi-bcm2835.c` if DT selects that controller and SPI core in `drivers/spi/`, datasheet. M3 trace kernel build and OF matching and source config. M2 trace firmware docs + systemd and deployment. M5 trace Linux syscalls/VFS and C backend/SDL. Cite exact commit/file/function/lines in final report; source path suggestions not proof. Use data sheet diagrams to explain bit fields, e.g. BCM17 GPFSEL1 shift=7×3=21, GPLEV0 bit17; verify actual register mapping and interrupt flow from chosen source. Do not claim GIC or DMA path always used unless verified.

## Report outline (25–30 pages; proposed 28 incl required contribution page depending teacher template)

1. Cover; contribution page immediately after cover (each real member name, task IDs, evidence, actual work). 2. Introduction/problem/requirements. 3. Architecture and selected ADR reasons. 4. Hardware schematic/BOM/pinout/power. 5. Boot and custom kernel build. 6. Device Tree and build reproducibility. 7. Button driver design, IRQ, debounce/state and UAPI. 8. LCD driver, SPI/RGB565 and UAPI. 9. App backend/graphics/features. 10. Integration, module→built-in, service. 11. Test method/results/limitations. 12. Conclusion/future work, references. Adjust allocation to teacher template, aim 25–30 pages, English if English class. Report real evidence not invented results. P2.1–2.5 differences explained (ARM32/SD/MMIO example vs ARM64/USB/framework). Explicit limitations: no guarantee every short tap, synchronous SPI, actual performance, missing optional features. Include code excerpts only after implementation and relevant to explanation, avoid dumping full kernel.

Demo script: intro requirement and rationale; hardware boot; terminal uname/config/driver nodes; CLI test independent; system monitor, clock and timer, button test and LCD patterns; show SDL mock and architecture; show built-in if achieved; Q&A. Ensure backup bootable USB release, manual launch, stop auto service for CLI tests. Do not present a fake test or pretend no issues.
