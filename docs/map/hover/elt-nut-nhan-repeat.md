# Tạo thêm lượt nhấn khi giữ

Vòng lặp chính bắt đầu lặp sau 1 giây. Bốn phím hướng trong menu lặp mỗi 300 ms. UP/DOWN trong Countdown lặp mỗi 80 ms.

`application/core/key_repeat.h:6`

```c
#define KEY_REPEAT_DELAY_MS 1000u
```

`application/core/key_repeat.c:12–24`

```c
    if (held == 0 || held != repeat->held)
    {
        repeat->held = held;
        repeat->next_ms = now_ms + KEY_REPEAT_DELAY_MS;
        return 0;
    }

    if (now_ms < repeat->next_ms)
    {
        return 0;
    }

    repeat->next_ms += interval_ms;
```

`application/core/app.c:24–25`

```c
static const uint8_t MENU_REPEAT_KEYS = KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT;
static const uint64_t MENU_REPEAT_INTERVAL_MS = 300;
```

`application/core/app.c:33`

```c
static const uint64_t COUNTDOWN_REPEAT_INTERVAL_MS = 80;
```

`application/core/app.c:62–65`

```c
static void update_countdown(AppInput in, uint8_t pressed)
{
    uint8_t held = in.keys & (KEY_UP | KEY_DOWN);
    pressed |= key_repeat_update(&countdown_repeat, held, in.now_ms, COUNTDOWN_REPEAT_INTERVAL_MS);
```
