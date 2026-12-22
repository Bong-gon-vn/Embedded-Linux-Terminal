# Phần mềm và công cụ

Nguồn hiện hành cho thành phần phần mềm, môi trường, công cụ, phiên bản đã thấy và các trường G1 còn thiếu. Các kết quả stock ngày 18/12/2026 đến từ log SSH và USB do người dùng cung cấp. Lần đối chiếu 21/12 đọc bản sao và kiểm công cụ sẵn có trên laptop. Custom kernel, driver và app chưa được xác minh trên Pi. [Phần cứng](hardware_info.md) · [Tiến độ](progress.md)

## Thành phần dự án

| Thành phần           | Quyết định và tài liệu cần đọc                                                                                                                                                                                                                                                               |
| -------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Hệ điều hành và boot | Raspberry Pi OS Lite ARM64 Stable chính thức, boot USB, initramfs mặc định, không U-Boot. Network Boot, TFTP và NFS hoãn. [Boot và deploy](../boot/boot-guide.md)                                                                                                                     |
| Linux kernel         | Nguồn chính thức [raspberrypi/linux](https://github.com/raspberrypi/linux), `ARCH=arm64`, `bcm2711_defconfig` đối chiếu stock config. Kconfig/Kbuild và DTC cho kernel, module và DT. [Kernel và Device Tree](software_n_tools.md#build-kernel-và-device-tree)                                                     |
| Driver tự viết       | Hai character device cho nút và LCD, mỗi thiết bị có một overlay. Kiểm thử module trước, tích hợp built-in sau. [Button](architecture.md#nguyên-tắc-triển-khai) · [LCD](architecture.md#nguyên-tắc-triển-khai) · [UAPI](phase0/08_INTERFACE_CONTRACTS.md)                                                             |
| Ứng dụng             | C17, đồ họa tự viết, menu, System Monitor, đồng hồ và bộ đếm, Hardware Test. CMake + Ninja. Backend Pi dùng device file và sysroot ARM64. Backend desktop dùng SDL2 để mô phỏng giao diện và input. Tách cache và output theo compiler/target. [Thiết kế ứng dụng](architecture.md#nguyên-tắc-triển-khai) |
| Chạy và tích hợp     | Chạy tay và systemd. [Triển khai và rollback](../boot/boot-guide.md)                                                                                                                                                                                                                  |

## OS, stock kernel và công cụ native

| Hạng mục | Kết quả quan sát |
|---|---|
| OS | Raspberry Pi OS Lite 64-bit, Debian GNU/Linux 13 Trixie, `DEBIAN_VERSION_FULL=13.8`, dpkg `arm64` |
| Image | Release 2026-12-16, pi-gen `stage2`, pi-gen commit `ac7da68984dee90bee0e581a3dd2af067ec824bd`. SHA256 của chính OS image còn TBD |
| Raspberry Pi Imager trên laptop khảo sát | Official stable 2.1.0, Linux amd64 AppImage. Người dùng xác nhận đã kiểm checksum khi cài. Các thành viên tự chọn cách cài phù hợp |
| `uname` | Linux `6.18.65+rpt-rpi-v8`, `#1 SMP PREEMPT`, Debian `1:6.18.65-1+rpt1`, build 2026-11-27, `aarch64` |
| `/proc/version` | `aarch64-linux-gnu-gcc-14`, GCC 14.2.0, Debian `14.2.0-19`, GNU Binutils 2.44. SMP và PREEMPT được báo, PREEMPT_RT chưa xác minh |
| Stock config | Có `/boot/config-6.18.65+rpt-rpi-v8`. Thiếu `/proc/config.gz` |
| Headers và Kbuild | Có `/usr/src/linux-headers-6.18.65+rpt-rpi-v8`, `/usr/src/linux-headers-6.18.65+rpt-common-rpi` và `/lib/modules/6.18.65+rpt-rpi-v8/build/Makefile` |
| Công cụ native trên Pi | GCC 14.2.0, GNU Make 4.4.1 và DTC 1.7.2 trên arm64 |

## EEPROM, firmware và USB

| Hạng mục | Kết quả quan sát |
|---|---|
| EEPROM bootloader | 2025/11/05 17:28:26, version `57db150d63864d47e6c9071f6b086a5401eb4e92`, release, timestamp `1762363706`, capabilities `0x0000007f` |
| `vcgencmd bootloader_config` | `[all]`, `BOOT_UART=0`, `WAKE_ON_GPIO=1`, `POWER_OFF_ON_HALT=0`. Output không khai báo trực tiếp `BOOT_ORDER` |
| Firmware | Sep 14 2026 14:49:30, `a86983925695a7e63166327d7c002d64040ed31d`, clean release |
| Trước first boot | `bootfs` 512 MiB vfat, `rootfs` 2.4 GiB ext4 |
| Sau first boot | `/dev/sda1` 512 MiB vfat tại `/boot/firmware`, PARTUUID `a5f8db07-01`. `/dev/sda2` 57.2 GiB ext4 tại `/`, PARTUUID `a5f8db07-02`. Rootfs tự mở rộng |
| Dung lượng tại thời điểm khảo sát | Root dùng 3.9 GiB, còn 51 GiB. Boot dùng 76 MiB, còn 429 MiB |

Thứ tự boot hiệu lực vẫn TBD từ bằng chứng hiện có. Khả năng boot USB đã được xác minh trên bộ Pi/USB khảo sát. Đường dẫn thiết bị và PARTUUID chỉ mô tả phiên này. Firmware, EEPROM và cấu hình boot gốc được giữ nguyên.

## Boot files và cấu hình stock

Quan sát thấy `kernel8.img`, `kernel_2712.img`, `initramfs8`, `initramfs_2712`, `bcm2711-rpi-4-b.dtb`, `config.txt`, `cmdline.txt`, `overlays/`, `start4.elf` và `fixup4.dat`. `kernel8.img` dùng gzip, kích thước giải nén báo 25512448 byte.

`config.txt` trước first boot có:

```ini
#dtparam=i2c_arm=on
#dtparam=i2s=on
#dtparam=spi=on
dtparam=audio=on
camera_auto_detect=1
display_auto_detect=1
auto_initramfs=1
dtoverlay=vc4-kms-v3d
max_framebuffers=2
disable_fw_kms_setup=1
arm_64bit=1
disable_overscan=1
arm_boost=1
```

`cmdline.txt` trước first boot có `console=serial0,115200`, `console=tty1`, `root=PARTUUID=a5f8db07-02`, `rootfstype=ext4`, `fsck.repair=yes`, `rootwait`, `resize`, `cfg80211.ieee80211_regdom=VN` và datasource NoCloud từ Imager. Đối chiếu riêng cmdline đang chạy sau first boot nếu cần xác nhận tham số còn hiệu lực.

**Đối chiếu tài liệu chính thức.** Với `auto_initramfs=1`, firmware tìm tên initramfs tương ứng, chẳng hạn `kernel8.img` và `initramfs8`. Bằng chứng hiện có ghi nhận file và thiết lập stock. Tương thích initramfs với custom kernel còn TBD. [Raspberry Pi config.txt](https://www.raspberrypi.com/documentation/computers/config_txt.html#auto_initramfs)

## SSH qua Ethernet và kết nối mạng

| Hạng mục | Kết quả quan sát |
|---|---|
| Host Xubuntu | Ethernet `eno1`, Wi-Fi `wlo1`. Profile NetworkManager `Pi-LAN` dùng IPv4 shared/DHCP, `connection.autoconnect=no`, tắt IPv6 riêng cho profile |
| Pi | SSH qua Ethernet trực tiếp thành công. `eth0` nhận địa chỉ DHCP, route metric 100. `wlan0` có IP, route metric 600. Hai đường hoạt động đồng thời |
| Môi trường khảo sát | Subnet riêng `10.42.0.0/24`, host `10.42.0.1/24`, Pi Ethernet `10.42.0.23/24`. Đây là địa chỉ của phiên khảo sát |
| DNS và ICMP | Resolve `deb.debian.org` thành công. Ping gửi 3, nhận 2, mất 33.33%, RTT trung bình 42.690 ms. Mẫu nhỏ, chất lượng mạng chưa được đánh giá |

**Quyết định kiến trúc.** USB boot và SSH Ethernet đã có bằng chứng. Q15 Network Boot/NFS/TFTP vẫn DEFERRED. DHCP shared của laptop phục vụ kết nối của phiên khảo sát. [Q02, Q03, Q04 và Q15](phase0/00_BASELINE.md#hạng-mục-còn-mở)

## Laptop và kiểm thử C17

| Hạng mục | Bằng chứng |
|---|---|
| Hệ điều hành host | Xubuntu, Ubuntu 26.04.1 LTS `resolute`, x86_64 |
| Compiler và linker trên host | Kiểm trực tiếp GCC native 15.2.0, `aarch64-linux-gnu-gcc-14` Ubuntu `14.3.0-14ubuntu1.1`, triple `aarch64-linux-gnu`, GNU ld 2.46 |
| Công cụ trên host | Kiểm trực tiếp Make 4.4.1, Bison 3.8.2, Flex 2.6.4, DTC 1.7.2, pahole 1.31, GDB multiarch 17.1 và dpkg-source 1.23.7 |
| Desktop | Kiểm trực tiếp CMake 4.2.3 và `pkg-config` nhận SDL2 2.32.64 với `-I/usr/include/SDL2 -D_GNU_SOURCE=1 -D_REENTRANT -lSDL2`. Shell khảo sát chưa tìm thấy `ninja`. Khảo sát WSL2 chưa có bằng chứng |
| Sysroot ứng viên | Cross GCC báo `/` từ `-print-sysroot`. M3/M5 vẫn cần xác minh sysroot, libc và thư viện đích cho Pi app |

Log ghi cùng `test.c` được build với `-std=c17 -Wall -Wextra`. Kết quả chạy native trên laptop đạt, con trỏ 8 byte. Kiểm trực tiếp source thử và loại ELF của hai binary có sẵn bằng `file` và `readelf`.

| Binary | Quan sát | Trạng thái chạy |
|---|---|---|
| `test_x86` | ELF64 x86-64 | Đạt theo log 18/12 |
| `test_arm64` | ELF64 AArch64, liên kết động, interpreter `/lib/ld-linux-aarch64.so.1` | Chưa chạy trên Pi |

Trên laptop Xubuntu ở lần khảo sát này, build ứng dụng SDL2, build module, thử Kbuild ARM trên x86_64 và custom kernel đều **NOT RUN**. Toolchain host trên đây là ứng viên G1. Compiler dùng để build stock kernel theo `/proc/version` là GCC 14.2.0 Debian `14.2.0-19`, GNU Binutils 2.44.

## Bản lưu chọn lọc của stock kernel

Theo log `dpkg-query` trên rootfs USB, image và headers `rpi-v8` khớp source package `linux 1:6.18.65-1+rpt1` và stock release `6.18.65+rpt-rpi-v8`. Log trên Pi ghi nhận headers `common-rpi` và `rpi-v8`, Kbuild Makefile, `/boot/config-6.18.65+rpt-rpi-v8` và tình trạng thiếu `/proc/config.gz`.

Bản lưu chọn lọc khoảng **52 MiB** theo log gồm kernel, initramfs, DTB `bcm2711-rpi-4-b.dtb`, cấu hình boot và kernel, `issue.txt` và `os-release`. Log đã đối chiếu hai nhóm với USB. Lần này tính lại SHA-256 của các bản sao có sẵn trên laptop bằng `sha256sum`. Chưa kiểm thử phục hồi.

| Nhóm | SHA-256 khớp |
|---|---|
| `kernel8.img` và `vmlinuz` rpi-v8 | `893b8a6de21c16d7e1031df0083a62b35804f5b9e7a0c44d60a5a8898fb1fecd` |
| `initramfs8` và `initrd.img` rpi-v8 | `6f288d72b2ef25c0b36890b854a8319332a639e8e3f384846c4806e75d42ca1c` |

Các giá trị dưới đây được đối chiếu trực tiếp trong bản sao stock config.

```text
CONFIG_PREEMPT=y
CONFIG_IKCONFIG=m
CONFIG_ARM64=y
CONFIG_SMP=y
CONFIG_ARCH_BCM2835=y
CONFIG_MODULES=y
CONFIG_MODULE_UNLOAD=y
CONFIG_MODVERSIONS=y
CONFIG_OF=y
CONFIG_OF_OVERLAY=y
CONFIG_SPI=y
CONFIG_SPI_BCM2835=m
CONFIG_SPI_SPIDEV=m
CONFIG_PINCTRL_BCM2835=y
CONFIG_GPIOLIB=y
CONFIG_GPIO_CDEV=y
```

SPI có trong cấu hình build, còn khảo sát runtime chưa thấy SPI controller hoạt động. M3 cần kiểm `Module.symvers` của đúng bộ headers nếu thử module ngoài cây trên stock kernel vì target bật `CONFIG_MODVERSIONS`. Context stock và custom được theo dõi riêng. [Building External Modules](https://docs.kernel.org/kbuild/modules.html#how-to-build-external-modules)

## Gói nguồn Raspberry Pi

Ba file có sẵn, nguồn theo log là kho gói Raspberry Pi. Đã đọc metadata `.dsc`, đối chiếu kích thước và tính lại SHA-256 hai tarball bằng `sha256sum`. Format là `3.0 (quilt)`, source `linux`, version `1:6.18.65-1+rpt1`. Chữ ký `.dsc` chưa xác minh. [Raspberry Pi package archive](https://archive.raspberrypi.com/debian/pool/main/l/linux/)

| File | Byte | Kiểm tra |
|---|---:|---|
| `linux_6.18.65-1+rpt1.dsc` | 20281 | Metadata đọc được |
| `linux_6.18.65.orig.tar.xz` | 155483608 | `c92606f956f09dc50b5a0e2af9e86763fce27ada1647de97f8d1ac8cfc95801d`, khớp `.dsc` |
| `linux_6.18.65-1+rpt1.debian.tar.xz` | 2565572 | `e5776ffcdb69332c264053888fc0931432ee623c8858bda76977630d7feb94c6`, khớp `.dsc` |

`Vcs-Git` trong `.dsc` trỏ đến [RPi-Distro/linux-packaging](https://github.com/RPi-Distro/linux-packaging.git). Lần khảo sát gói nguồn ban đầu chưa có commit và SHA-256 ảnh OS. Kết quả bổ sung ở [hồ sơ G1](#hồ-sơ-cần-chốt-tại-g1). Các digest trên định danh tarball nguồn. Khớp metadata kiểm tra tính toàn vẹn của file có sẵn. Việc xác thực nguồn phát hành còn mở. Ở bước này nhóm chưa áp patch hoặc build lại gói Debian.

## Hồ sơ cần chốt tại G1

### Khảo sát T04a của M3 ngày 22/12/2026

**G1 còn mở.** Các thông số dưới đây dùng để nhóm đối chiếu trước T04b. Tách biệt ảnh tham chiếu tải từ kho phát hành, USB đã boot của M2 và bản tự build trong môi trường thử.

| Đầu vào | Kết quả khảo sát | Cần chốt |
|---|---|---|
| Ảnh OS | [Raspberry Pi OS Lite ARM64, 16/12/2026](https://downloads.raspberrypi.com/raspios_lite_arm64/images/raspios_lite_arm64-2026-12-16/). SHA-256 tệp `2026-12-16-raspios-trixie-arm64-lite.img.xz` là `2e140981dbf6fd89b1eaae434229b35cd263a25347a95d7bd87021fcf7da970f` | M2 đối chiếu với tệp nén gốc đã dùng cho USB và xác nhận bộ quay lui |
| Kernel stock | Mục đầu của `debian/changelog` trong `linux_6.18.65-1+rpt1.debian.tar.xz` ghi [commit 5eafcb4f0fe5b158f2c91895d337cbe93bc55cdb](https://github.com/raspberrypi/linux/commit/5eafcb4f0fe5b158f2c91895d337cbe93bc55cdb). Hash vmlinuz trong gói trùng [bản lưu stock](#bản-lưu-chọn-lọc-của-stock-kernel) | M2/M3 đối chiếu nguồn với gói phát hành. Cây tại commit có thể khác bản đóng gói do patch của Debian |
| Đầu vào Kbuild | [Snapshot mã nguồn](https://codeload.github.com/raspberrypi/linux/tar.gz/5eafcb4f0fe5b158f2c91895d337cbe93bc55cdb) có SHA-256 `70d4954deed19d7591de8664d69d69aebd6bc8db6234e2769877e53808b183a9`. Đề xuất `ARCH=arm64`, `bcm2711_defconfig` và [pi4.fragment](../kernel/configs/pi4.fragment) với `CONFIG_SPI_BCM2835=y` | M3 ghi hash cấu hình cuối, toolchain và tên release sau khi nhóm chọn đầu vào |
| Toolchain | Máy thử Debian 13 x86_64 dùng GCC cross 14.2.0-19, GNU ld 2.44, Make 4.4.1, DTC 1.7.2. Log máy ảo Ubuntu 24.04.4 ghi GCC cross 14.2.0-4ubuntu2~24.04.2, GNU ld 2.42 | M3 so sánh cấu hình trước khi chọn toolchain. Hai máy trên khác laptop Xubuntu khảo sát trước |
| Sysroot app | Trích từ ảnh tham chiếu vào `~/ELT/sysroots/2026-12-16-raspios-trixie-arm64-lite/`. Chương trình C17 liên kết với libc ARM64 và in `ELT C17 arm64 8` trên QEMU user mode | M3/M5 kiểm thư viện và trình nạp động của ứng dụng thật |

#### Cách kiểm lại trên Linux x86_64

Từ thư mục gốc của repo, dùng Bash, Git, Make, curl, Python 3, dpkg-deb, tar, xz, debugfs, kmod, DTC, GCC cross 14, binutils và libc phát triển ARM64. Cài thêm qemu-user để chạy thử ELF. Các lệnh dưới chỉ khảo sát, không ghi lên USB hay nạp module.

~~~bash
bash kernel/build/probe.sh &&
bash kernel/build/source.sh &&
bash kernel/build/stock.sh &&
bash kernel/build/os.sh
~~~

Các script kiểm hash trước khi giải nén. Nếu đã có cây Linux ở `~/ELT/linux-source/`, bước kiểm lại cây hiện có chỉ so Makefile và defconfig. Thư mục `~/ELT/evidence/` chứa `host.txt`, `source.txt`, `stock-audit.txt`, `os.sha256`, `sysroot.txt` và `qemu.txt` khi có QEMU. M2 có thể chỉ kiểm tệp nén gốc bằng `bash kernel/build/os.sh "/đường/dẫn/ảnh.img.xz"`. Giữ cache, sysroot và log ngoài Git.

#### Phạm vi thử nghiệm

Bản thử riêng `6.18.65-v8-elt-m3-trial1` chạy trên QEMU với module mẫu. Các tệp và log ở gói bàn giao thử bên ngoài Git. Chưa kiểm chứng bản này trên Pi, chưa thử driver thật và chưa duyệt G1/G2. Đối chiếu [tiến độ](progress.md) và [yêu cầu bàn giao](phase0/08_INTERFACE_CONTRACTS.md#build-artifact-contract) trước khi dùng cho tích hợp.

Manifest custom còn cần branch và exact Linux commit, config/fragments và checksum, localversion, release, tên Image/DTB/DTBO, chính sách ký module, generated headers, `Module.symvers`, vermagic và hash. M3 bàn giao context khớp release cho M1/M4. Stock có `CONFIG_MODVERSIONS`, nên đo đúng context nếu thử module ngoài cây. `modules_prepare` riêng lẻ chưa sinh `Module.symvers` khi bật tùy chọn này. [Build artifact contract](phase0/08_INTERFACE_CONTRACTS.md#build-artifact-contract)

## Môi trường theo vai trò (Q04/Q11)

| Owner | Host được hỗ trợ |
|---|---|
| M1 Hardware/Button | Ubuntu WSL2 hoặc Linux Native |
| M2 Boot/Deployment/Integration | Ưu tiên Linux Native |
| M3 Kernel/Build | Ubuntu WSL2 hoặc Linux Native |
| M4 LCD | Ubuntu WSL2 hoặc Linux Native |
| M5 App/Graphics | Windows Native qua MSYS2 UCRT64 GCC, Ubuntu WSL2 hoặc Linux Native theo target |

Dùng build scripts chung và build context Pi do M3 cung cấp. Mỗi compiler/target có build directory và CMake cache riêng. SDL2 qua package manager, C17 + CMake/Ninja cho app.

## Công cụ

| Tool | Win11 | Linux | Layer | Function | Need |
|---|---|---|---|---|---|
| VS Code | native | native | all | edit/debug source/docs | recommended |
| Git/GitHub | native/web | native/web | all | history, PR, branches | required workflow |
| FigJam | web | web | all | editable architecture | design |
| Obsidian/Canvas | native | native | docs | đọc tài liệu và điều hướng sơ đồ | đang dùng để đọc |
| Markdown/Mermaid | native/web | native/web | all | textual docs/graphs, AI readable | required docs |
| EasyEDA Web | web | web | 1 | schematic, wiring reference | recommended |
| KiCad | native | native | 1 | alternative schematic | optional |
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

## Khảo sát bổ sung nếu thiếu bằng chứng

**Host — M2/M3.** Ghi checksum của đúng tệp OS image đã dùng và đối chiếu checksum phát hành. Ghi compiler và sysroot ứng viên của host. Thay đường dẫn ví dụ bằng đường dẫn thật.

```sh
sha256sum -- /path/to/raspios-image.img.xz
aarch64-linux-gnu-gcc --version
aarch64-linux-gnu-gcc -dumpmachine
aarch64-linux-gnu-gcc -print-sysroot
git -C /path/to/raspberrypi-linux rev-parse HEAD
```

HEAD của clone chỉ là commit ứng viên. M3 cần đối chiếu với metadata nguồn của gói stock kernel trước khi ghi là commit tương ứng.

**Target — M2/M3 trên Pi đã chạy và được phép truy cập.** Khi cần bổ sung bằng chứng cho boot hiện hành, lọc log initramfs bằng `journalctl -b -k --no-pager | grep -Ei 'initramfs|initrd'`, xác nhận mount bằng `findmnt --mountpoint /boot/firmware` và `findmnt --mountpoint /`. Có thể dùng `dpkg-query -W 'linux-image-*rpi-v8' 'linux-headers-*rpi-v8'` để ghi lại tên gói và phiên bản cho M3. Nếu cần rà cấu hình EEPROM, `rpi-eeprom-config | grep '^BOOT_ORDER='` chỉ đọc trường khai báo. Nếu dòng này vắng, ghi lại tình trạng đó. [Raspberry Pi bootloader configuration](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html#read-the-current-bootloader-configuration)


## Build kernel và Device Tree

1. Khóa đầu vào G1 trước khi build. Dùng source/commit đã duyệt, `bcm2711_defconfig` đối chiếu stock, output riêng và phiên bản riêng. Đối chiếu ARM64, USB/ext4, DT, devtmpfs, GPIO/IRQ/SPI và character device. Rootfs USB cần driver truy cập được khi boot.
2. Build `Image`, modules và DTBs. Install module vào staging với `INSTALL_MOD_PATH` để bảo vệ kernel host. Ghi log, hash, generated headers và `Module.symvers`. Bàn giao Image/DTB/DTBO cùng module tree và manifest cho M2.
3. G3 xác minh boot, mount và rollback trên Pi. Dùng build tree đúng release/config cho module. Kiểm probe, device nodes, quyền và ca độc lập ở G4. G6 kiểm built-in, chức năng và phục hồi bằng bản module đã thử.
4. DT mô tả tài nguyên. DTC tạo DTB/DTBO. Firmware áp overlay, kernel dùng `compatible` để bind driver. Kiểm property, pinctrl và CS khi có pinout xác nhận. [Overlay](../kernel/overlays/README.md) · [Giao ước](phase0/08_INTERFACE_CONTRACTS.md)

Nguồn tra theo việc: [Build kernel Pi](https://www.raspberrypi.com/documentation/computers/linux_kernel.html) · [Kbuild external modules](https://docs.kernel.org/kbuild/modules.html) · [GPIO descriptor](https://docs.kernel.org/driver-api/gpio/consumer.html) · [SPI](https://docs.kernel.org/driver-api/spi.html). Tài liệu môn học còn tại [PDF đề bài](references/Final%20Project%20Description%20HK1-26-27.pdf) và các ghi chú 2.1–2.5 trong `docs/references/`.
