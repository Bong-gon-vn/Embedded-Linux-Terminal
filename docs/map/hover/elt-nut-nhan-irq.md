# `button_irq()` đặt lại lịch chống dội

Trong ngắt, mỗi cạnh lên hoặc xuống dời lịch chạy của `k->work` đến 20 ms sau cạnh mới nhất. Đọc mức trong IRQ: không có.

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:18`

```c
#define DEBOUNCE_MS 20
```

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:71–76`

```c
static irqreturn_t button_irq(int irq, void *data)
{
 struct button_key *k = data;
 mod_delayed_work(system_wq, &k->work, msecs_to_jiffies(DEBOUNCE_MS));
 return IRQ_HANDLED;
}
```
