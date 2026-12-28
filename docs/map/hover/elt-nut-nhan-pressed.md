# `app_update()` nhận phím vừa nhấn

Vòng lặp chính so `in.keys` với `previous` để tạo `pressed`. Callback riêng khi nhả nút: không có. `previous` ghi mức đã nhả để lần nhấn sau được nhận.

`application/core/app.c:97–105`

```c
    uint8_t pressed = (uint8_t)(in.keys & ~previous);

    previous = in.keys & (uint8_t)~KEY_QUIT;
    tick = in.now_ms;

    if (page == PAGE_MENU)
    {
        uint8_t held = (uint8_t)(in.keys & MENU_REPEAT_KEYS);
        pressed |= key_repeat_update(&menu_repeat, held, in.now_ms, MENU_REPEAT_INTERVAL_MS);
```

`application/core/input.h:3`

```c
enum { KEY_UP=1u<<0, KEY_DOWN=1u<<1, KEY_LEFT=1u<<2, KEY_RIGHT=1u<<3, KEY_SELECT=1u<<4, KEY_RETURN=1u<<5, KEY_QUIT=1u<<6 };
```
