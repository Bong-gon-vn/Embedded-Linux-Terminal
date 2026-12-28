# `debounce()` đọc mức sau khoảng chờ

Worker của `system_wq` gọi `gpiod_get_value_cansleep()`. Giá trị logic 1 là nhấn và 0 là thả vì GPIO được khai báo active-low.

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:66–70`

```c
static void debounce(struct work_struct *work)
{
 struct button_key *k = container_of(to_delayed_work(work), struct button_key, work);
 sample(k, gpiod_get_value_cansleep(k->gpio));
}
```
