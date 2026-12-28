# Driver project_lcd

Nhận cả khung RGB565, so với khung trước và gửi vùng thay đổi qua SPI khi cập nhật từng vùng được bật.

`drivers/st7789/project_lcd.c:319–328`

```c
	if (!partial) {
		cur.x0 = 0;
		cur.y0 = 0;
		cur.x1 = lcd->width - 1;
		cur.y1 = lcd->height - 1;
		have = true;
	} else {
		for (y = 0; y < lcd->height; y++) {
			if (!lcd_row_diff(lcd, y, &row))
				continue;
```

## File liên quan

- `drivers/st7789/Makefile:13`
- `drivers/st7789/project_lcd.c:310`
- `drivers/st7789/project_lcd.c:470`
- `drivers/st7789/project_lcd.c:672`
