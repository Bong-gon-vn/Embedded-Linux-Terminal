#!/usr/bin/env python3
"""Sinh JSON Canvas từ working tree. Chỉ đọc repo và USB để dựng bằng chứng."""

import argparse
from collections import Counter, defaultdict
from datetime import datetime
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import subprocess
import textwrap


ROOT = Path(__file__).resolve().parents[2]
WORKSPACE = ROOT.parent
MAP = ROOT / "docs/map/cay-thu-muc.canvas"
WIDTH = 650
COLUMN = 790
GAP = 54
COLOR = {"green": "4", "yellow": "3", "red": "1"}
ICON = {"green": "🟢", "yellow": "🟡", "red": "🔴"}
TICK = chr(96)

DIRECTORIES = {
    ".": "Gốc dự án chứa cấu hình quản lý mã và tài liệu bàn giao.",
    ".obsidian": "Tầng tài liệu lưu thiết lập vault của repo.",
    ".obsidian/snippets": "Tầng tài liệu lưu CSS cho Obsidian.",
    ".vscode": "Tầng công cụ lưu thiết lập trình soạn thảo cục bộ.",
    "application": "Tầng ứng dụng khai báo hai target Pi và SDL2.",
    "application/apps": "Tầng ứng dụng chứa menu và các màn hình của M5.",
    "application/assets": "Tầng ứng dụng chứa tài nguyên giao diện.",
    "application/assets/admin": "Tầng ứng dụng chứa ảnh thử và giấy phép font.",
    "application/core": "Tầng ứng dụng xử lý nút, trạng thái và nhịp lặp phím.",
    "application/graphics": "Tầng ứng dụng vẽ vào framebuffer RGB565.",
    "application/platform": "Tầng ứng dụng nối lõi M5 với Pi và máy tính.",
    "application/platform/desktop": "Backend SDL2 lấy phím và vẽ cửa sổ trên máy tính.",
    "application/platform/pi": "Backend Pi đọc thiết bị nút và ghi khung hình vào LCD.",
    "boot": "Tầng khởi động hướng dẫn boot, chuẩn bị và khôi phục USB.",
    "boot/config": "Tầng khởi động dành chỗ cho cấu hình.",
    "boot/deploy": "Tầng triển khai dành chỗ cho script đưa bản build lên Pi.",
    "boot/network": "Tầng khởi động dành chỗ cho Network Boot đang hoãn.",
    "docs": "Tầng tài liệu mô tả kiến trúc, phần cứng, công cụ và tiến độ.",
    "docs/diagrams": "Tầng tài liệu chứa sơ đồ Mermaid theo từng luồng hệ thống.",
    "docs/phase0": "Tầng tài liệu lưu quyết định, giao ước và kế hoạch kiểm thử.",
    "docs/references": "Tầng tài liệu lưu đề bài và tài liệu tham khảo.",
    "docs/report": "Tầng tài liệu dành chỗ cho báo cáo.",
    "drivers": "Tầng driver chứa cấu hình Kbuild và mã ngoại vi trong repo.",
    "drivers/buttons": "Tầng driver nút mới có placeholder trong repo · mã M1 có ở artifacts của workspace.",
    "drivers/st7789": "Tầng driver LCD chứa mã 1.1 tự so khung và cập nhật vùng đổi qua SPI.",
    "hardware": "Tầng phần cứng lưu sơ đồ và bản bàn giao đấu nối.",
    "hardware/schematic": "Tầng phần cứng lưu bản đề xuất chân LCD trên Pi 4B.",
    "interfaces": "Tầng giao tiếp mô tả device file, dữ liệu và Device Tree.",
    "kernel": "Tầng kernel chứa build ARM64, overlay và bộ kiểm tra M3.",
    "kernel/build": "Tầng build chuẩn bị toolchain, kernel và module.",
    "kernel/configs": "Tầng kernel chứa cấu hình bổ sung cho Pi 4.",
    "kernel/overlays": "Tầng Device Tree khai báo nút và LCD trên Pi.",
    "kernel/patches": "Tầng kernel dành chỗ cho patch.",
    "kernel/tests": "Tầng kiểm thử xác minh DT, module và gói kernel.",
    "kernel/tests/qemu": "Tầng kiểm thử boot kernel trên máy ảo QEMU.",
    "kernel/tests/qemu/mod": "Tầng kiểm thử chứa module mẫu cho QEMU.",
    "tests": "Tầng kiểm thử hệ thống chứa kế hoạch và chương trình thử driver.",
    "tests/drivers": "Tầng kiểm thử driver gửi khung mẫu tới thiết bị LCD.",
    "tests/hardware": "Tầng kiểm thử dành chỗ cho bằng chứng phần cứng.",
    "tests/integration": "Tầng kiểm thử dành chỗ cho ca ghép hệ thống.",
}

APP_PURPOSE = {
    "admin": "màn hình Admin", "admin_font": "glyph cho Admin",
    "admin_members": "nội dung thành viên", "clock_app": "đồng hồ",
    "countdown": "đếm ngược", "menu": "menu chính", "snake": "game Snake",
    "stopwatch": "bấm giờ", "system_monitor": "số liệu CPU/RAM",
    "app": "lõi vòng lặp giao diện", "input": "bit của các phím",
    "key_repeat": "lặp phím khi giữ", "font": "vẽ ký tự", "framebuffer": "bộ đệm RGB565",
    "graphics": "vẽ hình cơ bản", "desktop_main": "entry point SDL2",
    "pi_main": "entry point Pi", "pi_input": "đọc trạng thái nút",
    "pi_display": "ghi khung LCD",
}

GREEN = {
    ".gitignore": "quy tắc bỏ file · Git áp dụng khi liệt kê untracked",
    ".gitattributes": "thuộc tính file do Git đọc ở gốc",
    ".obsidian/app.json": "cấu hình vault do Obsidian đọc",
    ".obsidian/appearance.json": "giao diện vault do Obsidian đọc",
    ".obsidian/core-plugins.json": "các core plugin do Obsidian nạp",
    ".obsidian/workspace.json": "bố cục vault do Obsidian ghi và khôi phục",
    ".vscode/settings.json": "cấu hình workspace cục bộ do VS Code đọc",
    "application/CMakeLists.txt": "CMake khai báo m5_desktop và m5_pi",
    "drivers/st7789/Makefile": "Kbuild đặt project_lcd.o vào target",
    "drivers/st7789/project_lcd.c": "Kbuild tạo project_lcd.o · version 1.1, có partial update",
    "kernel/build/copy-driver.py": "lọc nguồn driver · m3.sh và integrate.sh gọi",
    "kernel/build/integrate.sh": "ghép cây kernel · m3.sh và selftest.sh gọi",
    "kernel/build/m3.sh": "build kernel ARM64 · start.sh gọi chế độ review",
    "kernel/build/os.sh": "chuẩn bị OS/sysroot · start.sh gọi",
    "kernel/build/probe.sh": "kiểm toolchain · start.sh gọi",
    "kernel/build/source.sh": "lấy kernel nguồn · start.sh gọi",
    "kernel/build/stock.sh": "đối chiếu stock build context · start.sh gọi",
    "kernel/configs/pi4.fragment": "cấu hình Pi 4 · m3.sh nhập vào build",
    "kernel/overlays/project-buttons-overlay.dts": "khai báo sáu GPIO · overlay.sh biên dịch",
    "kernel/overlays/project-lcd-overlay.dts": "overlay.sh build nguồn 10 MHz · gói chạy chọn DTBO 8 MHz",
    "kernel/tests/check-dt.py": "kiểm Device Tree đã ghép · overlay.sh gọi",
    "kernel/tests/check-ko.sh": "kiểm hai module · m3.sh chép vào gói",
    "kernel/tests/check-pi.sh": "kiểm release và thiết bị · selftest.sh gọi kiểm lỗi",
    "kernel/tests/crc.py": "kiểm CRC symbol · driver.sh và m3.sh gọi",
    "kernel/tests/dtbo.py": "kiểm overlay · overlay.sh gọi",
    "kernel/tests/m3_verify.py": "kiểm config và metadata module · m3.sh gọi",
    "kernel/tests/measure.py": "gom số liệu · m3.sh chép vào gói",
    "kernel/tests/overlay.sh": "build và thử ghép hai DTBO · m3.sh gọi",
    "kernel/tests/qemu/boot-smoke.sh": "chạy QEMU với Image và initramfs · test-sdk.sh gọi",
    "kernel/tests/qemu/init.c": "chương trình /init · boot-smoke.sh biên dịch",
    "kernel/tests/qemu/mod/Makefile": "Kbuild khai báo m3_probe.o · test-sdk.sh dùng",
    "kernel/tests/qemu/mod/m3_probe.c": "module mẫu · Makefile cùng thư mục build",
    "kernel/tests/selftest.sh": "kiểm script M3 · start.sh gọi",
    "kernel/tests/verify-bundle.py": "xác thực bundle · m3.sh và driver.sh gọi",
}

YELLOW = {
    "AGENTS.md": "quy ước làm việc cho agent và nhóm",
    "README.md": "mục lục và bàn giao dự án",
    "application/assets/admin/OFL.txt": "giấy phép font · chưa thấy hook đóng gói",
    "application/assets/admin/cat.rgb565": "ảnh mèo thử · admin.c hiện không mở file",
    "boot/boot-guide.md": "quy trình boot và rollback thủ công",
    "docs/architecture.md": "kiến trúc và luồng tích hợp",
    "docs/hardware_info.md": "thông tin Pi, LCD và GPIO",
    "docs/obsidian_guide.md": "cách đọc sơ đồ trong Obsidian",
    "docs/progress.md": "tiến độ và gate bàn giao",
    "docs/software_n_tools.md": "baseline phần mềm, công cụ và bằng chứng USB",
    "docs/phase0/00_BASELINE.md": "quyết định và phạm vi",
    "docs/phase0/08_INTERFACE_CONTRACTS.md": "giao ước giữa các tầng",
    "docs/phase0/11_TEST_PLAN.md": "kế hoạch và tiêu chí kiểm thử",
    "docs/references/2.1.md": "tài liệu mục 2.1",
    "docs/references/2.2.md": "tài liệu mục 2.2",
    "docs/references/2.3.md": "tài liệu mục 2.3",
    "docs/references/2.4.md": "tài liệu mục 2.4",
    "docs/references/2.5.md": "tài liệu mục 2.5",
    "docs/references/FIGMA_GUIDELINES.md": "hướng dẫn làm sơ đồ trong Figma",
    "docs/references/Final Project Description HK1-26-27.pdf": "đề bài môn học",
    "drivers/Kconfig": "tệp rỗng · chưa nối menu Kconfig",
    "drivers/Makefile": "tệp rỗng · build dùng Makefile của ST7789",
    "drivers/st7789/Kconfig": "tùy chọn ELT_ST7789 · chưa xác nhận bản Pi dùng built-in",
    "drivers/st7789/README.md": "hướng dẫn LCD 1.1 và cách thử CLI",
    "interfaces/buttons.md": "giao ước dữ liệu nút",
    "interfaces/display.md": "giao ước khung RGB565",
    "interfaces/hardware.md": "giao ước đấu nối và binding",
    "kernel/.gitattributes": "quy tắc Git riêng cho cây kernel",
    "kernel/M3.md": "hướng dẫn thao tác build M3",
    "kernel/TRACE.md": "ghi chú truy vết kernel và driver",
    "kernel/build/collect-pi.sh": "thu bằng chứng trên Pi · chưa thấy caller tự động",
    "kernel/build/driver.sh": "build module ngoài cây · M3.md hướng dẫn gọi tay",
    "kernel/build/prepare.py": "chuẩn bị input build · M3.md hướng dẫn gọi tay",
    "kernel/build/start.sh": "điểm vào chuẩn bị host · chưa thấy caller tự động",
    "kernel/kernel-version.md": "ghi release và cấu hình kernel",
    "kernel/overlays/README.md": "hướng dẫn áp overlay",
    "kernel/tests/ACCEPTANCE.md": "quy trình nghiệm thu M3",
    "kernel/tests/compare.sh": "so hai build độc lập · M3.md hướng dẫn gọi tay",
    "kernel/tests/test-integration.sh": "test ghép fixture · chưa thấy caller tự động",
    "kernel/tests/test-sdk.sh": "kiểm SDK và QEMU · M3.md hướng dẫn gọi tay",
    "software.md": "tệp 0 byte · nội dung công cụ ở docs/software_n_tools.md",
    "tests/benchmark-plan.md": "kế hoạch đo hiệu năng",
    "tests/drivers/test_lcd.c": "CLI khung màu và benchmark · README có lệnh GCC, chưa khớp source với binary USB",
}
DIAGRAMS = [
    "toàn hệ thống", "boot", "ngắt GPIO", "đọc nút", "SPI LCD", "ứng dụng",
    "backend và số đo", "build module", "bàn giao", "gate", "truy vết thanh ghi", "Network Boot đang hoãn",
]


def run(*args):
    result = subprocess.run(args, cwd=ROOT, capture_output=True, check=True)
    return result.stdout


def git(*args):
    return run("git", *args).decode().strip()


def scan():
    candidates = set(run("git", "ls-files", "-z", "--cached", "--others").split(b"\0"))
    return sorted(
        name for raw in candidates if raw for name in [os.fsdecode(raw)]
        if not excluded(name) and (ROOT / name).is_file()
    )


def excluded(name):
    parts = PurePosixPath(name).parts
    if ".git" in parts or parts[:2] == ("docs", "map"):
        return True
    if any(part in {"build", "builds", "CMakeFiles", "__pycache__"} or part.startswith("cmake-build-")
           for part in parts[:-1]) and parts[:2] != ("kernel", "build"):
        return True
    return bool(re.search(r"(?:\.o(?:\.d)?|\.cmd|\.mod[^/]*|\.ko(?:\.(?:xz|zst|gz))?|\.dtbo|\.pyc)$", parts[-1]))


def read_text(path):
    return (ROOT / path).read_text(encoding="utf-8")


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest() if path.is_file() else None


def compare_runtime(usb):
    local = WORKSPACE / "artifacts/2026-12-23-m2-integration"
    bundle = local / "elt-m5-ad54926"
    old = local / "M4/project_lcd.ko"
    newest = WORKSPACE / "artifacts/2026-12-23-m4-v1.1-stock/project_lcd.ko"
    deployed = usb / "home/keodua/elt-test"
    usb_bundle = usb / "home/keodua/elt-m5-ad54926"
    version_11 = 'MODULE_VERSION("1.1")' in read_text("drivers/st7789/project_lcd.c")
    partial = "lcd_row_diff" in read_text("drivers/st7789/project_lcd.c")
    report = []
    if version_11 and partial:
        report.append("Repo: LCD 1.1, so vùng đổi bằng lcd_row_diff · DTS nguồn đặt 10 MHz.")
    if sha(bundle / "project_lcd.ko") and sha(bundle / "project_lcd.ko") == sha(newest):
        report.append("Workspace: module gói elt-m5-ad54926 khớp từng byte bản stock 1.1.")
    launcher = bundle / "run.sh"
    if launcher.is_file() and "dtoverlay -d . project-lcd-8mhz" in launcher.read_text():
        report.append("run.sh của gói chọn LCD 8 MHz và chạy m5_pi trên stock 6.18.65+rpt-rpi-v8.")
    if not usb.is_dir():
        report.append("USB chưa gắn ở đường dẫn đã chọn · chưa đối chiếu được nội dung.")
        return report
    for name in ("button_driver.ko", "project-buttons.dtbo", "project-lcd-8mhz.dtbo"):
        candidate = deployed / name
        if sha(candidate) and sha(candidate) == sha(bundle / name):
            report.append(f"USB elt-test/{name}: trùng từng byte với gói workspace.")
    if sha(old) and sha(old) == sha(deployed / "project_lcd.ko") and sha(old) != sha(newest):
        report.append("🔴 USB elt-test/project_lcd.ko trùng bản M4 cũ · khác module 1.1 có partial update.")
    old_app = deployed / "m5_pi"
    new_app = deployed / "m5_pi_v2"
    if old_app.is_file() and new_app.is_file():
        old_code, new_code = old_app.read_bytes(), new_app.read_bytes()
        if b"HARDWARE TEST" in old_code and b"SNAKE" in new_code and b"ADMIN" in new_code:
            report.append("🔴 USB elt-test/m5_pi còn Hardware Test · m5_pi_v2 có Admin và Snake.")
        if sha(new_app) != sha(bundle / "m5_pi"):
            report.append("🟡 USB m5_pi_v2 khác byte với gói ad54926 · chưa xác định build nguồn hoặc app chạy cuối.")
    if usb_bundle.is_dir():
        empty = sorted(path.name for path in usb_bundle.iterdir() if path.is_file() and path.stat().st_size == 0)
        if empty:
            report.append(f"🟡 USB elt-m5-ad54926 có {len(empty)} file 0 byte, gồm app và module LCD · gói trên USB chưa dùng được.")
    report.append("Đối chiếu USB chỉ đọc file, chưa xác nhận module đang nạp trong RAM của Pi.")
    return report


def tree_is_stale():
    tree = ROOT / "tree.txt"
    return tree.is_file() and "CMakeLists.txt" not in tree.read_text() and (ROOT / "application/CMakeLists.txt").is_file()


def load_classification(files):
    cmake = read_text("application/CMakeLists.txt")
    includes = defaultdict(list)
    for path in files:
        if path.startswith("application/") and Path(path).suffix in {".c", ".h", ".inc"}:
            for name in re.findall(r'^\s*#\s*include\s*"([^"]+)"', read_text(path), re.M):
                target = os.path.normpath(str(PurePosixPath(path).parent / name))
                includes[target].append(path)
    hashes = defaultdict(list)
    for path in files:
        real = ROOT / path
        if real.stat().st_size:
            hashes[sha(real)].append(path)
    duplicates = {path: peers for peers in hashes.values() if len(peers) > 1 for path in peers}
    result = {}
    for path in files:
        name = Path(path).name
        if path in GREEN:
            result[path] = ("green", GREEN[path])
        elif path in duplicates:
            peers = ", ".join(other for other in duplicates[path] if other != path)
            result[path] = ("red", f"trùng từng byte với {peers} · không xác định bản mới hơn")
        elif path == "tree.txt" and tree_is_stale():
            result[path] = ("red", "snapshot cũ, còn .gitkeep ở app và thiếu CMakeLists.txt cùng mã M5 hiện có")
        elif path == "hardware/schematic/ST7789_Pi4B_Ban_giao_M1.pdf":
            result[path] = ("red", "đề xuất cũ 240×320 dọc · overlay đang build khai báo 320×240 ngang")
        elif path in YELLOW:
            result[path] = ("yellow", YELLOW[path])
        elif path.startswith("application/") and Path(path).stem in APP_PURPOSE:
            role = APP_PURPOSE[Path(path).stem]
            if path in includes:
                result[path] = ("green", f"{role} · {Path(includes[path][0]).name} include")
            elif re.search(r"(?<![\w./-])" + re.escape(path.removeprefix("application/")) + r"(?![\w./-])", cmake):
                result[path] = ("green", f"{role} · CMake đưa vào target")
            else:
                result[path] = ("yellow", f"{role} · chưa thấy caller hoặc target")
        elif name == ".gitkeep":
            result[path] = ("yellow", "placeholder giữ thư mục, chưa có chức năng")
        elif path.startswith("docs/diagrams/") and (match := re.match(r"(\d+)_", name)):
            result[path] = ("yellow", "sơ đồ " + DIAGRAMS[int(match[1]) - 1])
        elif path == ".obsidian/snippets/mermaid-square-viewport.css":
            if "mermaid-square-viewport" in json.loads(read_text(".obsidian/appearance.json")).get("enabledCssSnippets", []):
                result[path] = ("green", "chỉnh khung Mermaid · appearance.json bật snippet")
            else:
                result[path] = ("yellow", "chỉnh khung Mermaid · vault repo chưa bật snippet")
        else:
            result[path] = ("yellow", "chưa tìm thấy bằng chứng tham chiếu")
    return result


def directory_tree(files):
    entries = defaultdict(list)
    children = defaultdict(set)
    for path in files:
        file = PurePosixPath(path)
        directory = str(file.parent)
        entries[directory].append(path)
        for parent in file.parents:
            if parent != PurePosixPath("."):
                children[str(parent.parent)].add(str(parent))
    return entries, children


def wrapped_height(lines):
    # Estimate conservatively using a narrow text column, including bullet indentation.
    return sum(max(1, len(textwrap.wrap(line, width=55, break_long_words=True))) for line in lines)


def make_canvas(files, state, usb):
    entries, children = directory_tree(files)
    nodes, edges = [], []
    totals = Counter(status for status, detail in state.values())

    def place(directory, depth, top):
        positions = []
        next_y = top
        for name in sorted(children[directory]):
            first, last = place(name, depth + 1, next_y)
            positions.append((first, last))
            next_y = last + GAP
        paths = entries[directory]
        counts = Counter(state[path][0] for path in paths)
        label = {".": "green", "drivers": "green", "kernel": "green", "application/platform": "green"}.get(directory)
        label = label or ("green" if counts["green"] else "red" if counts["red"] and not counts["yellow"] else "yellow")
        lines = [f"## {TICK}{directory}/{TICK}" if directory != "." else "## Embedded-Linux-Terminal /",
                 "", DIRECTORIES.get(directory, "Thư mục dự án chưa xác định tầng."), ""]
        for path in sorted(paths):
            status, detail = state[path]
            flag = f"{ICON[status]} " if status != label else ""
            lines.append(f"- {flag}{TICK}{PurePosixPath(path).name}{TICK} · {detail}")
        if not paths:
            lines.append("Các file nằm trong thư mục con.")
        height = max(145, 80 + 24 * wrapped_height(lines))
        span = next_y - GAP - top if positions else 0
        y = top + max(0, (span - height) // 2)
        bottom = max(top + span, y + height)
        nodes.append(dict(id=f"dir:{directory}", type="text", text="\n".join(lines), x=depth * COLUMN,
                          y=y, width=WIDTH, height=height, color=COLOR[label]))
        for name in sorted(children[directory]):
            edges.append(dict(id=f"to:{name}", fromNode=f"dir:{directory}", fromSide="right",
                              toNode=f"dir:{name}", toSide="left", toEnd="arrow"))
        return top, bottom

    place(".", 0, 0)
    notes = [
        "## Chú thích và mốc đối chiếu", "",
        f"Ngày vẽ {datetime.now().astimezone().isoformat(timespec='seconds')}",
        f"HEAD {git('rev-parse', 'HEAD')}",
        "Quét working tree tại lúc vẽ, gồm file chưa commit và cấu hình local bị ignore.",
        "Bỏ .git, output build và docs/map. Artifact/USB chỉ dùng đối chiếu, ngoài cây repo.", "",
        f"🟢 Đang dùng ({totals['green']}) · Có bằng chứng build, include, script hoặc công cụ đọc.",
        f"🟡 Chưa chắc ({totals['yellow']}) · Có thể là tài liệu hay lệnh gọi tay, chưa có bằng chứng theo tiêu chí xanh.",
        f"🔴 Bản cũ hoặc trùng ({totals['red']}) · Đối chiếu nội dung hoặc byte.",
        f"Tổng {len(files)} file, {len(nodes)} thư mục.", "", "### Bản tích hợp và USB", "",
        *(f"- {line}" for line in compare_runtime(usb)),
    ]
    height = 100 + 24 * wrapped_height(notes)
    nodes.append(dict(id="legend", type="text", text="\n".join(notes), x=0, y=-height-GAP,
                      width=WIDTH, height=height))
    return {"nodes": nodes, "edges": edges}


def verify(data, files):
    nodes = data["nodes"]
    ids = {node["id"] for node in nodes}
    assert len(nodes) == len(ids)
    listed = []
    per_column = defaultdict(list)
    for node in nodes:
        per_column[node["x"]].append((node["y"], node["y"] + node["height"]))
        if not node["id"].startswith("dir:"):
            continue
        directory = node["id"].removeprefix("dir:")
        for row in node["text"].splitlines():
            if row.startswith("- "):
                name = row.split(TICK)[1]
                listed.append(str(PurePosixPath(directory, name)))
    assert Counter(listed) == Counter(files), (set(files) - set(listed), set(listed) - set(files))
    assert len(data["edges"]) == len(nodes) - 2
    assert all(edge["fromNode"] in ids and edge["toNode"] in ids for edge in data["edges"])
    assert WIDTH < COLUMN
    for intervals in per_column.values():
        ordered = sorted(intervals)
        assert all(left[1] <= right[0] for left, right in zip(ordered, ordered[1:]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--usb-root", type=Path, default=Path("/run/media/bonggon/rootfs"))
    parser.add_argument("--check", action="store_true", help="Chỉ xác minh Canvas hiện có.")
    args = parser.parse_args()
    files = scan()
    if args.check:
        data = json.loads(MAP.read_text())
    else:
        state = load_classification(files)
        data = make_canvas(files, state, args.usb_root)
        verify(data, files)
        MAP.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n")
        for level in ("yellow", "red"):
            print(f"\n{ICON[level]}")
            for path, (status, detail) in state.items():
                if status == level:
                    print(f"{path} · {detail}")
        print(Counter(status for status, _ in state.values()))
    verify(json.loads(MAP.read_text()), files)
    print(f"{len(files)} file / {len(data['nodes']) - 1} thư mục · khớp danh sách quét và không chồng thẻ.")


if __name__ == "__main__":
    main()
