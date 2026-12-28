# Cập nhật snapshot rồi đánh thức bên chờ

Worker lưu `b->state`, tăng `b->generation` và đánh thức `b->wait`. Queue lưu từng sự kiện nhấn/thả: không có.

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:59–64`

```c
  b->state = next;
  b->generation++;
  changed = true;
 }
 spin_unlock_irqrestore(&b->lock, flags);
 if (changed) wake_up_interruptible(&b->wait);
```
