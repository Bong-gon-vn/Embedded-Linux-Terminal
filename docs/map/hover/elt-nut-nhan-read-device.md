# `buttons_read()` trả một byte khi app gọi `read()`

Callback chạy trong ngữ cảnh tiến trình gọi syscall. Nó chép snapshot hiện tại sang userspace, lưu `s->seen` rồi trả 1.

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:115–126`

```c
 if (!len) return 0;
 if (len != 1) return -EINVAL;
 if (mutex_lock_interruptible(&s->read_lock)) return -ERESTARTSYS;
 spin_lock_irqsave(&b->lock, flags);
 if (b->dead) { spin_unlock_irqrestore(&b->lock, flags); ret = -ENODEV; goto out; }
 state = b->state; gen = b->generation;
 spin_unlock_irqrestore(&b->lock, flags);
 if (copy_to_user(buf, &state, 1)) { ret = -EFAULT; goto out; }
 spin_lock_irqsave(&b->lock, flags);
 s->seen = gen; s->initial = false;
 spin_unlock_irqrestore(&b->lock, flags);
 ret = 1;
```

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:143–146`

```c
static const struct file_operations fops = {
 .owner = THIS_MODULE, .open = buttons_open, .release = buttons_release,
 .read = buttons_read, .poll = buttons_poll,
};
```
