# Gửi khung hình

Bỏ qua khung trùng rồi ghi cả khung mới theo thứ tự byte cao trước.

`application/platform/pi/pi_display.c:58–67`

```c
    if (shown_valid && memcmp(shown, pixels, sizeof(shown)) == 0)
    {
        return 0;
    }

    /* The driver expects the high byte first. */
    for (int i = 0; i < FRAME_PIXELS; i++)
    {
        out[2 * i] = (uint8_t)(pixels[i] >> 8);
        out[2 * i + 1] = (uint8_t)pixels[i];
```

## File liên quan

- `application/platform/pi/pi_display.c:54`
- `application/graphics/framebuffer.h:4`
