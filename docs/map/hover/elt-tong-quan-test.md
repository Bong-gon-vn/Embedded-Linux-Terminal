# Kiểm thử LCD

Chương trình build riêng bằng GCC ghi khung màu hoặc mẫu thử vào cùng thiết bị LCD mà app dùng.

`tests/drivers/test_lcd.c:91–99`

```c
static int send_frame(int fd)
{
	ssize_t n = write(fd, frame, frame_size);

	if (n != (ssize_t)frame_size) {
		printf("       write tra %zd, errno %d (%s)\n", n, errno, strerror(errno));
		return 0;
	}
	return 1;
```

## File liên quan

- `tests/drivers/test_lcd.c:15`
- `tests/drivers/test_lcd.c:93`
- `tests/drivers/test_lcd.c:357`
