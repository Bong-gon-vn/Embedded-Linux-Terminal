# Trình mô phỏng SDL2

Đọc phím máy tính và hiển thị khung RGB565 trong cửa sổ SDL2.

`application/platform/desktop/desktop_main.c:7`

```c
SDL_UpdateTexture(t,NULL,framebuffer,SCREEN_WIDTH*(int)sizeof(uint16_t));
```

## File liên quan

- `application/CMakeLists.txt:23`
- `application/platform/desktop/desktop_main.c:7`
