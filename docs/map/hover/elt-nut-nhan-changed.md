# `sample()` thấy bit nút đổi?

Worker tính `next` theo `v` và `k->bit`. Nếu đọc GPIO lỗi, thiết bị đã dừng hoặc bit giữ nguyên thì dừng tại đây.

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:53–58`

```c
 u8 next;
 bool changed = false;
 if (v < 0) return;
 spin_lock_irqsave(&b->lock, flags);
 next = v ? b->state | BIT(k->bit) : b->state & ~BIT(k->bit);
 if (!b->dead && next != b->state) {
```
