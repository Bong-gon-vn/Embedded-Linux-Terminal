# 07 — Application, graphics and backend (M5)

## Structure and dependencies

**LOCKED C17** cho app. C17 là bản hiệu chỉnh C11, đủ cho dự án và có hỗ trợ rộng từ compiler hiện đại. Giữ yêu cầu tương thích ở C17. Kernel driver theo chuẩn và coding style của kernel đã chọn. CMake chooses build target at configure time; native desktop Windows/Linux with SDL2, ARM64 Pi with target libc/sysroot and no SDL2 requirement. `application/core/` event loop/app state/navigation/input policy/time, `graphics/` framebuffer + primitives/font, `apps/` menu/monitor/clock/timer/test, `platform/pi/` and `platform/desktop/` backend. All core/graphics/app modules depend only on common API, not SDL headers, Linux paths or device fds. Pi backend uses read/poll/write and system metrics; desktop backend maps keys to same state, uses SDL texture and window, mock/adapted metrics clearly labeled. SDL2 is not a CPU/kernel/SPI emulator, only validates UI and behavior. No C++/LVGL for baseline. App dùng CMake + Ninja, SDL2 từ package manager. Desktop Windows dùng MSYS2 UCRT64 GCC, Linux dùng GCC native, Pi dùng GCC ARM64 và sysroot khớp OS. Tách build directory/cache theo target và compiler. Phiên bản cụ thể và phiên bản tối thiểu đã test vẫn TBD. If desired native Pi build can use CMake/GCC on Pi. Keep compiler warnings and tests for both.

## Common backend contract (draft; no actual C code)

| Operation | Input | Output/behavior |
|---|---|---|
| platform_init | config | context or error; initial button snapshot; frame dimensions |
| wait_input | timeout or deadline | ready/timeout/error/quit; no busy loop; returns latest snapshot on ready |
| get_input_state | context | logical stable six-bit mask; initial/resync |
| present | canonical full-frame buffer | success/error; Pi serializes high byte first, SDL renders correct texture values |
| get_metrics | context | CPU/RAM/temp/storage/uptime/arch/kernel data + validity flags |
| monotonic_time / wall_time | context | elapsed monotonic timestamp / date-time |
| shutdown | context | release device fds/window/renderer/texture/resources |

API names illustrative not final ABI. Keep frame dimensions constants agreed with UAPI. Desktop conversion must not just upload high-byte-first bytes as host-native SDL RGB565 without conversion; canonical u16 values and backend-specific serialization avoids endian mistake. Use SDL events, keydown/keyup, ignore SDL auto-repeat for raw state because core handles repeat; map arrows→directions, Enter→SELECT, Esc→RETURN; support combinations, clear state on focus loss, handle close/quit. Simulate coalescing policy for tests (latest state, no historical queue replay); do not claim exact Linux IRQ/debounce simulation. SDL window resizing can scale nearest neighbor, logical buffer theo geometry G2 (320×240 dự kiến); verify orientation. SDL video operations main thread where required.

## Event loop and input policy

Initialize platform/graphics/app state, read initial buttons, suppress action on held keys until release if required. Compute next monotonic deadline for UI refresh, timers, hold/repeat, metrics. Wait for device readiness or timeout (Pi poll; desktop SDL event wait with timeout). Read stable state snapshot if new, compare old/new, update per-key press/release timestamps; process timers every iteration (including input wake), not only timeout, otherwise continuous input starves clock. Decide actions according to active screen. Use monotonic time for durations; wall clock for current date/time. Redraw dirty frame only; synchronous present may block, so after return recompute elapsed time/deadlines and resync if stalled; do not replay missed repeat ticks or input history. Khi đổi màn hình, chặn nút đang giữ đến lúc nhả. On slow recovery choose discard stale action, require release for held keys; stall threshold TBD. State+notification cannot reconstruct missed transitions; if press/release ended before read, ignore. On poll/read errors or missing driver, log, bounded retry or terminate gracefully; do not spin. Use one event loop initially; no extra threads until profiling shows need. Signal handling for clean stop; no complex operations in signal handler.

### Input policy — LOCKED

- Dùng monotonic clock và keyboard repeat cho UP/DOWN/LEFT/RIGHT. Hold khởi đầu **500 ms**, chu kỳ repeat **33 ms**. M5 có thể tinh chỉnh sau test. Ngừng repeat khi nhả. SELECT và RETURN không repeat.
- Sau stall hoặc đổi màn hình, resync snapshot mới và release gating cho phím đang giữ. Không replay input cũ hay catch-up repeat. Ngưỡng stall cụ thể TBD. Tách update UI khỏi render và gộp thay đổi vào frame mới nhất.
- Hardware Test dùng nhấn RETURN bình thường để kiểm bit và giữ liên tục **2 giây** để thoát. Các màn hình khác dùng RETURN quay lại như thường. Keyboard repeat và thời lượng giữ thoát đều NOT RUN.
- Debounce ở driver. Hold/repeat và action ở app, dùng thời điểm quan sát stable state.

## Graphics

Allocate 320×240 u16 RGB565 buffer (153600 B provisional); clip all pixel writes, verify x,y range and multiplication/array length; primitives clear, set pixel, line, rectangle outline/fill, bitmap font/character/string, color conversion RGB888→RGB565 by quantization R>>3/G>>2/B>>3. Use known red F800 green 07E0 blue 001F. Keep pixel storage canonical host-native integer; wire serialization in Pi backend; font licensing/source recorded; simple ASCII first, Vietnamese font optional if feasible, no huge dependency. Dirty flag means entire frame needs redraw; partial update later. No UI or graphics logic inside kernel. Drawing tests on host, test out-of-bounds, clipping negative coords/edge cases, text length. Do not rely on exact desktop scale to validate real panel.

## Feature specification

| Module | Minimum behavior | Input / output | Notes |
|---|---|---|---|
| Main Menu | select among System Monitor, Clock & Timer, Hardware Test; return to menu | state/actions→selected screen | no game menu entry until implemented; current item highlight |
| System Monitor | CPU, RAM, SoC temp, storage, uptime, kernel release, architecture | Linux metrics→formatted display | show N/A when unavailable; no new sensor driver |
| Clock | local time/date | REALTIME→HH:MM:SS/date | Pi4 no battery RTC; NTP/manual; timezone configured |
| Stopwatch | start/pause/resume/reset | MONOTONIC→elapsed | accumulate paused duration; don't depend on refresh frequency |
| Countdown | set duration, start/pause/reset, visual completion | MONOTONIC deadline→remaining | no buzzer/audio; visual indicator; do not underflow |
| Button Test | 6 states + hex/binary mask | current raw logical stable state | show pressed before/after; nhấn RETURN để kiểm, giữ 2 giây để thoát |
| LCD Test | solid colors, corner markers, patterns | generated frame→display | cycle pattern using button; visual proof needed |
| Driver Status | open/read/poll/write diagnostics and known failure | backend status→text | do not claim GPIO/SPI hardware OK solely from open/write; desktop simulation label |
| Performance Test | measure synchronous frame transfer | monotonic elapsed→ms/frame/FPS estimate | proposed P1, not benchmark yet |

System Monitor: `/proc/stat` cumulative CPU counters sampled twice; usage = non-idle delta / total delta; decide idle+iowait interpretation, avoid double count guest times; handle first sample and counter reset. `/proc/meminfo` MemTotal and MemAvailable (used=total-available), units; thermal zone type + temp (often millidegrees), don't assume thermal_zone0 blindly; `statvfs` usage of actual root mount, distinguish available vs free reserved blocks; `/proc/uptime`; `uname()` arch/kernel; network IP optional. Linux backend real data; desktop Windows mock or OS-specific adapter, not Linux /proc assumption; label SIMULATED. Refresh metrics about once/sec proposed, handle parse failures and invalid values. No shell command injection or unnecessary root permissions.

## Deployment and tests

Build native SDL executable for each host, Pi executable with ARM64 sysroot/library versions matching target; verify `file`/ELF architecture and required libs; no host libs. Manual run first; M2 adds systemd service. One instance owns fds. App chạy non-root với group elt và udev 0660. Dừng service trước manual run. Host unit tests for bitmask/actions/clock logic/graphics, integration with SDL keyboard and focus loss, mock coalescing/slow present/error; then Pi real tests. App may develop before kernel/driver using contract. Deliver source, CMake config, build instructions, desktop binary and ARM64 binary in release artifacts (not committed), tests, usage guide, screenshots/photos of real results later.
