# `buttons_poll()` báo có dữ liệu để đọc

Callback chạy khi tiến trình gọi `poll()`. Nó đăng ký `b->wait` và báo đọc được ở lần đầu hoặc khi `b->generation` đổi. Lời gọi `poll()` trong app Pi: không có.

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:131–141`

```c
static __poll_t buttons_poll(struct file *file, poll_table *wait)
{
 struct session *s = file->private_data;
 struct buttons *b = s->b;
 unsigned long flags; __poll_t mask = 0;
 poll_wait(file, &b->wait, wait);
 spin_lock_irqsave(&b->lock, flags);
 if (b->dead) mask = EPOLLERR | EPOLLHUP;
 else if (s->initial || s->seen != b->generation) mask = EPOLLIN | EPOLLRDNORM;
 spin_unlock_irqrestore(&b->lock, flags);
 return mask;
```
