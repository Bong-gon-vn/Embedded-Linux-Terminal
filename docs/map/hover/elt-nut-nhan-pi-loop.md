# `main()` đọc nút rồi gọi `app_update()`

Vòng lặp chính đọc một byte non-blocking, giữ sáu bit thấp trong `keys` và chuyển cùng thời gian monotonic qua `AppInput`.

`application/platform/pi/pi_input.c:5`

```c
int pi_input_open(const char*path){return open(path,O_RDONLY|O_NONBLOCK|O_CLOEXEC);}
```

`application/platform/pi/pi_input.c:6`

```c
ssize_t n=read(fd,&v,1);if(n==1){*keys=v&0x3f;return 0;}
```

`application/platform/pi/pi_main.c:10`

```c
AppInput in={keys,monotonic_ms()};app_update(in);app_render();
```
