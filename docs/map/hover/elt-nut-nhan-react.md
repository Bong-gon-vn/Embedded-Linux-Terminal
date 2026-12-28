# App đổi trạng thái rồi vẽ lại

Ví dụ trong menu, UP đưa con trỏ lên một hàng nếu có ô phía trên. `app_render()` vẽ trạng thái mới trước khi vòng lặp gửi khung ra LCD.

`application/core/app.c:124–130`

```c
        if (pressed & KEY_UP)
        {
            if (selected >= MENU_COLUMNS)
            {
                selected -= MENU_COLUMNS;
            }
        }
```

`application/platform/pi/pi_main.c:10`

```c
app_update(in);app_render();if(pi_display_present(lcd,framebuffer)<0)
```

`application/platform/pi/pi_main.c:10`

```c
struct timespec delay={0,16000000};nanosleep(&delay,NULL);
```
