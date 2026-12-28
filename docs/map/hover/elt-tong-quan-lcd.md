# Màn hình ST7789

Overlay đặt LCD 320×240 tại SPI0 CE0 và khai báo các chân DC, reset và backlight.

`kernel/overlays/project-lcd-overlay.dts:30–42`

```dts
			project_lcd: lcd@0 {
				compatible = "elt,st7789";
				reg = <0>;                       /* CE0 */
				spi-max-frequency = <10000000>;  /* 10 MHz */
				spi-cpol;                        /* SPI mode 3 */
				spi-cpha;

				dc-gpios = <&gpio 5 0>;          /* GPIO_ACTIVE_HIGH */
				reset-gpios = <&gpio 6 1>;       /* GPIO_ACTIVE_LOW */
				backlight-gpios = <&gpio 12 0>;  /* qua mạch cấp tải, không kéo dòng BL trực tiếp */

				width = <320>;                   /* hướng ngang */
				height = <240>;
```

## File liên quan

- `kernel/overlays/project-lcd-overlay.dts:30`
- `drivers/st7789/project_lcd.c:169`
