# 03 — Boot, Deployment & Integration (M2)

## USB boot sequence

Pi 4 Boot ROM in SoC → EEPROM bootloader on board → BOOT_ORDER chooses USB mass storage → boot firmware/config from FAT32 → resolve base DT + overlays, load ARM64 kernel Image into RAM, pass cmdline/DT → kernel init, initramfs theo cơ chế mặc định của OS, mount rootfs ext4 → PID1 systemd → services/udev → custom drivers probe and device nodes ready → app service. Do not confuse logical sequence with every firmware internal microstep; see official Pi EEPROM boot flow for exact version. Boot ROM immutable, EEPROM config shared across storage media, boot files editable. No U-Boot required. Do not flash or change EEPROM without owner's consent, because it affects friend's IoT use too.

Layout dự kiến của USB dự án, dung lượng và phân vùng thực tế TBD: partition 1 FAT32 (firmware, config.txt, cmdline.txt, kernel8.img or explicit custom image, board DTB, overlays/*.dtbo, initramfs theo cơ chế OS); partition 2 ext4 root (arm64 userspace, /usr /etc /lib/modules/<release>, app binary, service). On modern Raspberry Pi OS FAT mount often /boot/firmware; older course uses /boot; use `findmnt`/`lsblk -f`, do not guess mount point. `/` root filesystem vs `/root` home. Kernel code loaded into RAM, not entire rootfs. Modules on rootfs, built-in compiled into Image. ARM64 kernel filename `kernel8.img` convention; custom name only if configured and verified. Keep stock firmware, use matching kernel+DTB+modules. `cmdline.txt` single line with correct root identifier and rootwait if applicable; avoid editing other OS.

## Khảo sát, stock USB boot và khóa môi trường

T03a/T04a xác nhận quyền dùng Pi và USB riêng, nhận diện USB, chuẩn bị backup và chọn stock image để thử. Sau đó T03b stock USB boot và thu log trước G1/G2. T04b dùng log và khảo sát để khóa môi trường tại G1. Lượt này chỉ sửa tài liệu, các thao tác Pi/USB vẫn NOT RUN. [Task và gate](10_TASKS_GATES.md)

## Initial setup checklist (no destructive commands supplied here)

- Confirm Pi model, USB and adapter, preserve friend's SD/USB. Identify target by model/size/serial, not just `/dev/sdX`. Backup needed data before Imager (writes/erases target). Giữ nguyên EEPROM nếu USB boot hoạt động. Nếu cần sửa, xác nhận riêng với chủ sở hữu.
- Use Raspberry Pi Imager for Raspberry Pi OS Lite ARM64 Stable chính thức, giữ cơ chế initramfs mặc định, record image filename/date/hash and selected boot device. Set unique username, SSH key/secure credentials, network only as required; no default/shared credentials in repo.
- Connect USB (appropriate port), boot, ensure USB selected by current BOOT_ORDER; if unsupported/old EEPROM, consult official recovery workflow, borrow SD if needed. Do not promise USB boot on unverified firmware.
- SSH qua LAN hoặc Wi-Fi, kể cả Ethernet qua router hoặc direct link với cấu hình phù hợp. Host and Pi need compatible IP addressing; direct Ethernet can use static addresses or configured DHCP. No Internet required once artifacts/services installed, but initial downloads/time sync may need network. USB-C cable not a substitute for Ethernet/SSH.
- Verify `uname -m` (aarch64), `uname -r`, `/etc/os-release`, root mount source, SSH connectivity, space, boot config and firmware version. Save baseline logs; note boot paths. Keep known-good USB backup or recoverable files outside Pi.

## Deployment bundle and rollback

M3 produces Image, matching board DTB/DTBO, modules tree, build manifest. M1/M4 provide tested .ko and CLI tests; M5 provides ARM64 app binary + dependencies. M2 verifies SHA256, target arch, release, source commit, config, DT compatibility; install on intended USB only. Prefer backup of boot config, vendor kernel + DTB + modules and known-good custom release. Stage copy without overwriting rollback files; preserve alternate boot entry/config; ensure initramfs policy if OS uses it. Reboot once after kernel changes with owner scheduling; verify exact expected uname, DT binding, root mount, driver status. If failure, stop and restore known-good boot config/image/DTB/modules set from host Linux (USB mounted safely), or use recovery media. Do not blindly overwrite /boot/firmware or /lib/modules. Keep logs before retry. Repeated reboot during others' test forbidden. App-only changes do not require reboot. Kernel module changes stop app, unload only if safe/no open fd, load matching new module, verify. Built-in cannot unload; redeploy kernel and reboot.

## systemd service — LOCKED policy

Một instance, user non-root, group `elt`, udev `0660`. Dùng sudo khi cần quản trị. systemd auto-start với device dependency phù hợp kết hợp bounded retry và readiness thật. Dùng `Restart=on-failure`, delay và rate limit, log vào journal, stop sạch khi SIGTERM. Tên user/unit, dependency cụ thể, timeout/retry/rate limit là TBD. Manual mode dừng service trước app hay test driver. Manual test ở G5, cold boot và restart ở G6, đều NOT RUN.

## Network Boot/NFS — DEFERRED

Tài liệu giữ để tham khảo. Network Boot dùng DHCP/TFTP để nạp boot files, NFS root là filesystem runtime cần server. Hai cơ chế độc lập. Xem [sơ đồ lịch sử](../diagrams/12_network_optional.mmd). Q15 ngoài G0–G7 và P0/P1.

Nếu Q15 được mở lại, phần tham khảo cần phân biệt bốn tổ hợp boot media/rootfs. NFS root cần server luôn sẵn sàng và rootfs ARM64 riêng. TFTP phục vụ giai đoạn boot. Mạng thử phải cách ly, chỉ export tới các địa chỉ được phép và tránh phát DHCP trên LAN dùng chung. Cần xác minh hỗ trợ EEPROM, firmware, IP và NFS root của kernel/initramfs, đồng thời giữ đường phục hồi bằng USB. [Nguồn Pi remote access](https://www.raspberrypi.com/documentation/computers/remote-access.html)

## Deliverables

boot/boot-guide.md, boot/config/ (sanitized templates), boot/deploy/ scripts after approval, boot/network/ giữ làm tham khảo (DEFERRED); manifest, backup/restore instructions, SSH/cold boot/systemd test evidence. M2 phụ trách luồng boot/deploy, việc quản lý lịch Pi và quyền SSH theo Q14 PROPOSED.
