# Vòng lặp trên Pi

Mở hai thiết bị, đọc nút, cập nhật giao diện và gửi khung đã vẽ.

`application/platform/pi/pi_main.c:10`

```c
AppInput in={keys,monotonic_ms()};app_update(in);app_render();
```

## File liên quan

- `application/CMakeLists.txt:31`
- `application/platform/pi/pi_main.c:10`
