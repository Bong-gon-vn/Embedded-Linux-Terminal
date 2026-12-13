# Kernel target và version manifest

**LOCKED** Raspberry Pi 4 Model B, ARM64 (`ARCH=arm64`), Raspberry Pi OS Lite ARM64 Stable, initramfs mặc định, Raspberry Pi Linux chính thức, `bcm2711_defconfig` đối chiếu stock config. GCC `aarch64-linux-gnu-` cross-build chính, native Pi dự phòng. WSL2 và Linux Native dùng build scripts chung, Kconfig/Kbuild cho kernel và driver. Kiểm thử hai driver dưới dạng module trước, sau đó tích hợp built-in. [Baseline](../docs/phase0/00_BASELINE.md)

| Trường | Trạng thái |
|---|---|
| OS image release/SHA256, stock kernel, firmware/EEPROM, phân vùng/mount và tương thích initramfs | **TBD**, M2/M3 |
| Raspberry Pi Linux source URL | Repo chính thức `raspberrypi/linux`. Branch và exact commit SHA **TBD** |
| Fragments, saved `.config`, SHA-256 và localversion | **TBD**, theo phiên bản kernel được chọn |
| GCC/binutils version, dependency versions và ARM64 sysroot | **TBD**. Prefix `aarch64-linux-gnu-` đã khóa |
| Kernel release, expected Image name, board DTB/DTBO và module signing policy | **TBD**, đồng bộ với boot bundle |
| Build tree, generated headers, `Module.symvers`, module vermagic và hash | **TBD**, ghi từ bản build thực tế |

## Khảo sát và khóa phiên bản

T04a khảo sát OS, kernel, host, toolchain và sysroot. M2 dùng image ứng viên để chạy stock boot T03b trên USB riêng sau khi xác nhận quyền. T04b đối chiếu log stock với khảo sát và khóa phiên bản/môi trường ở G1. T06 dùng manifest G1 để build baseline. G3 ghi release và build context thực tế. Custom overlay và driver sử dụng contract G2 ở phần có phụ thuộc. [Trình tự task](../docs/phase0/10_TASKS_GATES.md)

## Tiêu chí bàn giao build context

M3 cung cấp cho M1/M4 cùng exact source commit, final `.config`, toolchain, kernel release và output tree với generated headers, `Module.symvers`. Kiểm tra architecture, symbol versions và chính sách ký theo release. Module Pi dùng target build context. Giữ riêng CMake cache/output cho mỗi compiler và target. `modules_prepare` riêng lẻ chưa tạo `Module.symvers` khi bật `CONFIG_MODVERSIONS`. M2 đối chiếu manifest trước triển khai và giữ bản rollback tương ứng. [Thiết kế build](../docs/phase0/04_KERNEL_BUILD.md) · [Build artifact contract](../docs/phase0/08_INTERFACE_CONTRACTS.md) · [Sơ đồ build module](../docs/diagrams/08_build_module.mmd)
