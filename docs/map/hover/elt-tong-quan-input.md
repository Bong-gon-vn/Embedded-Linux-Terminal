# Đọc nút

Đọc một byte từ thiết bị nút và lấy sáu bit thấp, với UP ở bit 0.

`application/platform/pi/pi_input.c:6`

```c
ssize_t n=read(fd,&v,1);if(n==1){*keys=v&0x3f;return 0;}
```

## File liên quan

- `application/platform/pi/pi_input.c:5`
- `application/core/input.h:3`
