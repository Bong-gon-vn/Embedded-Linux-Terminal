# 14 — References and mapping to course

## User-provided course sources (included verbatim in references/)

- [Final Project Description HK1-26-27.pdf](../references/Final%20Project%20Description%20HK1-26-27.pdf): official assignment, choice 2 and final report; read original PDF text. Course PDF is authority for grading. Course video summaries below are user-provided Markdown summaries, not original verified video recordings.
- [2.1.md](../references/2.1.md): P2.1 local kernel build Pi4, ARM32 zImage, modules/DTBs, boot config and uname. Adapt architecture/USB paths.
- [2.2.md](../references/2.2.md): P2.2 Ubuntu host cross compile, ARM32 toolchain, FAT32/ext4 SD staging, INSTALL_MOD_PATH, deployment. Adapt ARM64 and USB.
- [2.3.md](../references/2.3.md): P2.3 procfs module, module_init/exit, proc_create, proc_ops vs old fops, user copies, insmod/rmmod/dmesg. Learning precursor; project uses char devices, not procfs replacement.
- [2.4.md](../references/2.4.md): P2.4 char device, major/minor, cdev/class/device, fops, C/Python testing, class_create version variation. Apply modern matching API and robust lifetime.
- [2.5.md](../references/2.5.md): P2.5 direct MMIO GPIO LED example, BCM2711 address and registers, ioremap, raw volatile pointer. Study to bit level; project uses GPIO descriptor/SPI framework, avoid competing MMIO and hardcoded GPIO0. Ask teacher acceptance.
- [FIGMA_GUIDELINES.md](../references/FIGMA_GUIDELINES.md): official board and palette, repository tree conventions. Old architecture example ARM32 not binding.

## Official technical references checked for this handoff (2026-12-12)

| Source | Use / finding |
|---|---|
| [Raspberry Pi Linux kernel](https://www.raspberrypi.com/documentation/computers/linux_kernel.html) | Pi4 ARM64 bcm2711_defconfig, Image, cross-toolchain; Pi kernel build support for BCM2711 ARM32 removed from 6.18 |
| [Pi computer hardware / EEPROM](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html) | USB boot/BOOT_ORDER, boot flow and recovery |
| [Pi configuration](https://www.raspberrypi.com/documentation/computers/configuration.html) | overlays resolved by firmware, kernel8 naming |
| [config.txt](https://www.raspberrypi.com/documentation/computers/config_txt.html) | boot options, check actual OS paths |
| [Pi remote access](https://www.raspberrypi.com/documentation/computers/remote-access.html) | SSH and network boot/NFS setup |
| [Pi getting started](https://www.raspberrypi.com/documentation/computers/getting-started.html) | Imager/boot media |
| [Pi OS](https://www.raspberrypi.com/documentation/computers/os.html) | 64-bit and 32-bit OS distinction |
| [Linux GPIO descriptor consumer](https://docs.kernel.org/driver-api/gpio/consumer.html) | GPIO logical values, can-sleep access, gpiod_to_irq |
| [Linux GPIO driver API](https://docs.kernel.org/driver-api/gpio/driver.html) | gpiochip/irqchip relationships |
| [Linux SPI API](https://docs.kernel.org/driver-api/spi.html) | spi_device/controller, messages/transfers, synchronization and transfer constraints |
| [Linux external modules](https://docs.kernel.org/kbuild/modules.html) | exact Kbuild context and Module.symvers requirements |
| [Raspberry Pi OS 64-bit announcement](https://www.raspberrypi.com/news/raspberry-pi-os-64-bit/) | explicit compatibility rationale |
| [PyTorch release matrix](https://github.com/pytorch/pytorch/blob/main/RELEASE.md) | Linux aarch64/x86_64 wheel platforms |
| [TensorFlow pip installation](https://www.tensorflow.org/install/pip) | Linux AArch64 CPU packages maintained by AWS |
| [Node.js supported platforms](https://github.com/nodejs/node/blob/main/BUILDING.md#supported-platforms) | Linux arm64 Tier1, armv7 Experimental from v24 |
| [Rust platform support](https://doc.rust-lang.org/rustc/platform-support.html) | aarch64 GNU Linux Tier1, armv7 hardfloat Tier2 |

## Additional reference starting points (verify selected revision before implementation)

- BCM2711 ARM peripherals datasheet: https://datasheets.raspberrypi.com/bcm2711/bcm2711-peripherals.pdf — register/physical/bus mapping; not exact module pinout.
- ST7789 variant datasheet example: https://dl.espressif.com/dl/schematics/LCD_ST7789.pdf — verify actual module and controller revision first.
- Pi Linux source: https://github.com/raspberrypi/linux — pin commit. GPIO/IRQ/SPI/controller files depend on chosen kernel. Linux docs: https://docs.kernel.org/ ; DT spec: https://www.devicetree.org/specifications/ ; SDL2 docs: https://wiki.libsdl.org/SDL2/FrontPage ; CMake: https://cmake.org/cmake/help/latest/ ; systemd: https://www.freedesktop.org/software/systemd/man/ .
- Earlier discussed Ollama Linux ARM64 distribution and GitHub Actions native arm64 runners: https://github.com/ollama/ollama/blob/main/docs/linux.mdx ; https://github.blog/changelog/2025-08-07-arm64-hosted-runners-for-public-repositories-are-now-generally-available/ . These are illustrative ecosystem references, not dependencies or verified Pi performance benchmarks.

Reference links are living documentation; check applicability during T04a and use the pinned source revision selected at G1. Do not equate official Pi kernel build policy with removal of all upstream ARM32 support.
