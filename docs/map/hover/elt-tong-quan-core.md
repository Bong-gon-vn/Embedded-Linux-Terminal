# Lõi giao diện M5

Nhận trạng thái phím và thời gian để cập nhật trang đang mở rồi vẽ khung 320×240.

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

## File liên quan

- `application/CMakeLists.txt:9`
- `application/core/app.c:89`
- `application/core/app.c:330`
- `application/graphics/framebuffer.h:4`
