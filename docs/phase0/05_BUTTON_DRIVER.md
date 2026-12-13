# 05 — Custom Button Driver (M1)

## Requirement and decisions

Custom kernel character device; GPIO descriptor API, hardware IRQ both edges, DT overlay, debounce in kernel, State + Notification, one-byte stable state. No event FIFO/history. Application interprets short/hold/repeat/chords. Driver does not know UI screens. A (state only) requires periodic read, B (FIFO) preserves history but may replay stale inputs after freeze; C keeps current state with notification, coalesces intermediate transitions by design. A/B/C are UAPI choices, all can use IRQ and debounce. C selected because UI cares current state and avoids replay; no guarantee every short tap seen. CPU speed alone doesn't guarantee delivery (scheduling/blocking SPI/IO). A 20ms debounce filters physical bounce, not app stalls.

## Logical states and flow

Electrical idle high, press low (LOCKED pull-up, ưu tiên pull-up nội, switch nối GND). GPIO controller senses edge, GPIO irqchip and interrupt controller dispatch Linux IRQ to registered handler. IRQ handler should do minimal safe work: schedule/restart per-button delayed work, return, no sleeping/busy delay; use kernel workqueue timer support, not user-space timer. Debounce worker reads logical GPIO through descriptor API in sleepable context (`gpiod_get_value_cansleep` if needed). Each physical edge restarts debounce window; at expiration sample latest value, compare stable bit; update bit and change generation once only if changed. If edge occurs during sample/publication, coordinate per-button generation/deadline to avoid publishing stale sample or losing reschedule. Re-read or reject stale work, test both edges and concurrent buttons. Q08 khóa mặc định ban đầu 20 ms, M1 chỉnh sau test và ghi lý do; a 20ms pulse may be filtered, not guaranteed captured. Giữ delayed work riêng cho từng nút theo Q08. No 20ms sleep inside hard IRQ. Both edges mean holding creates no extra IRQ; driver state remains pressed.

## Lifecycle

Probe via DT compatible → validate six GPIO resources → configure input/pull via pinctrl → initialize state, locks, wait queue, work structs, IRQ mappings → register IRQ both edges (ensure no interrupt hits uninitialized state) → reconcile initial state after enabling IRQ to avoid setup race → register char device and publish node only when ready. Error unwind reverse order; never expose half-initialized state. `devm_` resources where suitable but explicit cancel/sync ordering still required. Registration may use dynamic major/minor and cdev/class/device_create (or miscdevice if approved and learning goals still met). Proposed cdev style matches P2.4. Define `owner`, `open/release`, `read/poll`, no writes. No hardcoded major/GPIO numbers.

When remove/unbind: mark dying, prevent new opens, wake waiters with hangup/error, stop/synchronize IRQ, cancel delayed work synchronously (ensure no requeue), unregister cdev/device; retain backing state for any open fd until reference count permits free. Devm alone does not guarantee open-fd lifetime. Single Reader đã khóa, with refusal to unload while app active; still handle unbind safely. Avoid sleeping with spinlock or copying to user inside hard IRQ. Module ref prevents unsafe unload, but device unbind independent of module refs. On shutdown stop input operations safely.

## Data and notification (see contract)

`state` u8, reserved bits 6–7 zero, `generation` kernel-side u64 change counter or equivalent (not part of 1-byte UAPI), per-open `seen_generation` and initial unread flag. Protect state+generation snapshot atomically with lock; 6 workers may update concurrently. No lost bit updates due read-modify-write race. Poll registration with `poll_wait()` before checking generation/readiness; after stable state change publish under lock then wake wait queue outside lock as appropriate. Read snapshot in process context; copy_to_user outside spinlock; acknowledge only snapshot generation after successful copy so changes while copying remain pending. Concurrent calls on same fd either serialize or document single-threaded reader. Poll should remain readable while new generation pending; wake is not event queue; if press+release before read, returns final state, maybe same as previous, no synthetic action. No wake on unchanged stable sample. Return readiness on first open (initial snapshot), including held keys. Error signals and cleanup specified in 08.

## Edge examples

- Initial idle 0x00, UP press after debounce 0x01; UP held, no new IRQ; SELECT pressed while UP held 0x11; release UP 0x10; release SELECT 0x00.
- Active-low physical pin 0 maps logical pressed 1 via descriptor. Do not manually invert twice.
- App blocks writing LCD, UP press+release occurs: generation increments twice, current state 0x00; poll ready, read final 0x00; app compares state, does no action. Sau stall, áp dụng release gating cho phím đang giữ.
- `poll()` sleeps while no pending state, may return on timeout/interrupt; app must check timers even if continuous input. Unlike GPIO polling, it needn't repeatedly sample physical GPIO. `read()` snapshot available independently; can read for diagnostics or resync. `poll()` readiness reflects unseen state version, not a count of events.

## Test without LCD

CLI tool reads initial byte, waits with poll timeout, prints timestamped stable mask and transitions; test all 6 individually, combos, long hold, bounce, rapid press/release, sleeping process, continuous unchanged state, missed intermediate press intended behavior, second open policy, invalid read size, failed copy and removal if supported, repeated load/unload with no leaks. Use scope/logic analyzer if available, compare GPIO waveforms to driver logs; absence of visual repeat not proof no IRQ storm. No test results yet.

## Knowledge and outputs

Trace DT→platform device→probe→gpiod→gpiochip/pinctrl→GPLEV/edge registers→irqchip→generic IRQ→ISR→delayed work→lock+state→wake→scheduler→poll/read→VFS→copy_to_user. Explain MMIO physical/bus/virtual distinction, active-low and bitmask, concurrency, process vs IRQ context, timer/workqueue, why no replay. Deliver drivers/buttons/ source/Kbuild/Kconfig contribution, CLI test, DT property requirements, UAPI sign-off, logs and test evidence.
