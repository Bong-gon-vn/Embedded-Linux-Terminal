# 11 — Test and acceptance plan (BT01 đạt, các bài còn lại NOT RUN)

Luồng target: sau khảo sát và xác nhận Pi/USB riêng, chạy stock USB boot T03b trước G1/G2. Dùng kết quả để khóa G1, rồi kiểm self-built kernel, module, tích hợp Pi, built-in và service theo phụ thuộc. Kiểm tra host/desktop và phần cứng ngoại vi có thể đi song song khi đủ điều kiện tương ứng. BT01 có bằng chứng từ terminal người dùng cung cấp ngày 2026-12-18. Đã thấy boot từ USB đúng thiết bị, rootfs mở rộng, `aarch64`, OS/boot mount và SSH Ethernet. BT02 và các bài custom/hardware chưa chạy. [Bằng chứng BT01](../software_n_tools.md#eeprom-firmware-và-usb) Each test record: test ID, date, tester, board/OS/kernel/toolchain/commit, setup and steps, expected vs observed, status PASS/FAIL/BLOCKED/NOT RUN, artifact link, fault owner and retry. Do not claim simulated results as physical evidence.

| ID | Stage / action | Expected result | Owner |
|---|---|---|---|
| HW01 | Verify exact board and TFT label/pinout/datasheet | model and rails documented | M1/M4 |
| HW02 | Power off continuity/short check, safe rails/GND | no shorts, GPIO signal 3.3V compatible | M1 |
| HW03 | Validate six switches idle/press electrical levels | stable expected levels, no conflicting pin | M1 |
| HW04 | Inspect BL supply/control | current rating safe, no direct heavy GPIO load | M1/M4 |
| BT01 | T03b, cold boot stock OS từ USB riêng trước G1/G2, sau xác nhận T03a | Rootfs đúng USB, aarch64, ghi release/boot mount và kết quả SSH | M2 |
| BT02 | Xác minh media dùng chung trước/sau stock boot | Media dự án khác được giữ nguyên. Nếu cần sửa EEPROM, có xác nhận riêng trước thao tác | M2 |
| BT03 | Deploy self-built bundle, reboot | uname expected release, rootfs/DT/module tree match | M2/M3 |
| BT04 | Restore known-good release in controlled drill | boots after rollback; no data loss | M2 |
| K01 | Cross-build exact commit/config | Image/DTB/modules outputs, recorded compiler/hash | M3 |
| K02 | Reproduce build context on another host | compatible artifacts/build (hash may differ unless reproducible config) | M3 |
| K03 | Check resolved DT and driver binding | correct compatible, GPIO/CS owned once, no spidev conflict | M3 |
| K04 | Verify module arch/vermagic/symbol compatibility | load matching .ko; mismatched rejected without force | M3 |
| B01 | Open button device, read initial idle/held | 1 byte correct, poll initial ready | M1 |
| B02 | Press/release each key | exact bit positions, reserved zero | M1 |
| B03 | Simultaneous UP+SELECT, then all | 0x11, 0x3F, independent release | M1 |
| B04 | Repeated bounce waveform / mechanical test | one stable change per actual accepted transition | M1 |
| B05 | Long hold 2–5s | stable pressed no synthetic repeats from driver | M1 |
| B06 | poll no changes, timeout then button change | sleep/wake, no busy loop or permanent readiness | M1 |
| B07 | Pause reader; press/release repeatedly; resume | latest snapshot, no replay, poll may signal same final state | M1 |
| B08 | Change during read/copy/concurrent workers | coherent bitmask, unseen generation stays pending | M1 |
| B09 | Read 0/1 byte, kích thước sai và copy lỗi | Return 0 cho count 0, snapshot cho count 1, EINVAL với count khác. EFAULT không ack | M1 |
| B10 | Second open, removal/close, unload/reload | documented EBUSY/offline; no hang/UAF; only safe controlled unbind | M1 |
| L01 | LCD driver probe and /dev node | correct binding, init logs, no conflict | M4 |
| L02 | Fill red/green/blue/white/black | actual colors correct (photo/visual) | M4 |
| L03 | Corners, checkerboard, quadrant labels | row-major, orientation/offset correct | M4 |
| L04 | Write frame đúng kích thước, kích thước dương sai, copy lỗi | Trả đủ số byte frame hợp lệ. Wrong size trả `EINVAL`, copy lỗi trả `EFAULT`. Hai trường hợp lỗi không phát SPI | M4 |
| L04 (zero-length) | Trên fd LCD đã mở hợp lệ, gọi `write(fd, buffer, 0)` giữa hai giao dịch frame đã hoàn tất | Trả đúng `0`. Khoảng gọi không có SPI transfer cho LCD, kể cả command. Ghi return value và kiểm bằng SPI trace/instrumentation hoặc logic analyzer | M4 |
| L05 | Multiple frames and measured SPI duration | stable output, measured throughput, no overheating | M4 |
| L06 | SPI error handling and second writer | Trả lỗi SPI phù hợp, không trả thành công một phần. Retry toàn frame khi an toàn. Open khác trả EBUSY | M4 |
| L07 | Stop/unload/reload, controlled offline | no leak/UAF; safe screen/backlight state | M4 |
| A01 | Native SDL on Windows/Linux | window appears with expected logical geometry | M5 |
| A02 | keyboard 6 keys, combinations/focus loss | same bitmask, no stuck key | M5 |
| A03 | graphics known colors/clipping/corners/font | correct pixels; no buffer overflow | M5 |
| A04 | menu navigate/return | consistent screen state | M5 |
| A05 | Test keyboard repeat, stall và đổi màn hình | Chỉ bốn phím hướng repeat, hold 500 ms và interval 33 ms ban đầu, SELECT/RETURN không repeat, release gating và không catch-up | M5 |
| A06 | simulated slow present/reader stall + spam | no action backlog; release gating if held | M5 |
| A07 | System monitor values and invalid input | true Linux Pi values, desktop mock labeled; N/A on failure | M5 |
| A08 | clock and time change | wall time shown; stopwatch/countdown unaffected by wall clock jump | M5 |
| A09 | start/pause/resume/reset countdown/stopwatch | elapsed monotonic correct, no underflow, visual completion | M5 |
| A10 | sustained input while timer active | timers still progress, no starvation | M5 |
| A11 | Hardware Test gồm nhấn và giữ RETURN | Nhấn RETURN hiển thị bit, giữ liên tục 2 giây mới thoát, LCD pattern và trạng thái đúng | M5 |
| A12 | missing device/permissions/failed present | clean error/log, bounded retry, no spin | M5 |
| I01 | ARM64 app manual against two .ko | end-to-end button → UI → LCD | M2/all |
| I02 | run for prolonged period (e.g. 30min proposed) | stable, no accumulating memory/CPU issues | all |
| I03 | full frame while input changes | responsive per measured latency; no replay | all |
| I04 | custom drivers built-in (=y), reboot | devices present without loading project .ko; matching config evidence | M2/M3 |
| I05 | repeat B/L/A core cases on built-in | same UAPI and real functionality | all |
| I06 | systemd cold boot, readiness, stop và restart | Device dependency + bounded retry, Restart=on-failure, delay/rate-limit, một instance, dừng service trước manual | M2/M5 |
| I07 | Quyền device với user non-root | udev 0660, group elt, truy cập theo quyền, sudo chỉ quản trị | M2 |
| I08 | unplug/power loss scenarios only safely | documented recovery; avoid deliberate unsafe disconnect/write corruption | M2 |

Q15 Network Boot/NFS là DEFERRED và không nằm trong test gate. Tham khảo [benchmark Q07](../../tests/benchmark-plan.md) cho số liệu CPU/RAM/storage, SPI, FPS, latency, nhiệt và điện năng.

## L04

Chạy ca zero-length trên fd LCD đã mở hợp lệ, khi không có frame hay SPI background cho LCD. Ghi riêng return value và bằng chứng không có command/pixel transfer trong khoảng gọi, sau đó thử lại một frame hợp lệ. Ca này được kiểm ở G4 và chạy lại trong regression built-in ở G6.

## Demo acceptance

Boot own USB into custom ARM64 kernel; show uname, modules/probe logs and /dev nodes; demonstrate CLI tests (stop app to avoid exclusive open), then app with 6 physical keys, menu/monitor/clock/timer/hardware test. Show LCD color/corner pattern and bitmask combination. If built-in achieved, show kernel config =y, no project .ko loaded, device functionality after reboot. If only module, honestly report achieved requirement level and blocker. Show SDL parallel development and source architecture. Explain why IRQ + state/notify, why SPI framework, why ARM64. Capture evidence, not fabricated screenshots. Report measured values with conditions (SPI clock, frame size, kernel, board, method), not theoretical numbers called benchmark.
