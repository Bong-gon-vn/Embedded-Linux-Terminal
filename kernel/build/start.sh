#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")/../.."
if (( EUID == 0 )); then echo 'Chạy bằng tài khoản Ubuntu thường, không thêm sudo trước bash.' >&2; exit 1; fi
if [[ $(uname -m) != x86_64 ]]; then echo 'Bộ cài này dành cho Ubuntu x86_64 trên VMware.' >&2; exit 1; fi
if ! grep -qx 'ID=ubuntu' /etc/os-release; then echo 'Cần Ubuntu trong máy ảo để dùng bộ cài này.' >&2; exit 1; fi
echo 'Bước 1/3. Cài công cụ trên Ubuntu. Chỉ apt dùng sudo.'
sudo apt-get update
sudo apt-get install -y git curl ca-certificates build-essential gcc-14-aarch64-linux-gnu \
  binutils-aarch64-linux-gnu libc6-dev-arm64-cross flex bison bc libssl-dev \
  libelf-dev libncurses-dev dwarves device-tree-compiler rsync kmod cpio \
  e2fsprogs qemu-user qemu-system-arm gzip unzip zstd xz-utils python3 file dpkg-dev
echo 'Bước 2/3. Kiểm tra GCC 14, DTC và biên dịch chương trình C cho ARM64.'
bash kernel/build/probe.sh
echo 'Bước 3/3. Lấy mã nguồn Pi 4 và đối chiếu cấu hình gốc.'
bash kernel/build/source.sh
bash kernel/build/stock.sh
bash kernel/build/os.sh
bash kernel/build/m3.sh review
echo 'Đã kiểm tra Device Tree. Xem ~/ELT/evidence/ và kernel/M3.md trước khi build.'
bash kernel/tests/selftest.sh | tee "$HOME/ELT/evidence/selftest.txt"
(cd "$HOME/ELT/evidence" && tar -czf "$HOME/ELT/M3-review.tar.gz" host.txt source.txt stock-audit.txt os.sha256 sysroot.txt qemu.txt review.config review-from-*.txt dt-*/checks.txt selftest.txt)
echo 'Bộ log để đối chiếu với nhóm nằm ở ~/ELT/M3-review.tar.gz'
