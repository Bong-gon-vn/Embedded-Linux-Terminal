// SPDX-License-Identifier: GPL-2.0
/*
 * project_lcd.c - LCD Driver ST7789 cho Embedded Linux Terminal (M4)
 *
 * Thực hiện UAPI-LCD v1 (interfaces/display.md, docs/phase0/08_INTERFACE_CONTRACTS.md):
 *   - Character device /dev/project_lcd, chỉ mở O_WRONLY, một writer duy nhất
 *     (lần mở thứ hai trả EBUSY).
 *   - write(count = 0): trả 0, không phát SPI (kể cả command).
 *   - write(count != width*height*2): trả EINVAL, không phát SPI.
 *   - copy_from_user lỗi: trả EFAULT, không phát SPI.
 *   - Khung hợp lệ: copy đủ khung, đặt vùng vẽ, gửi qua SPI bằng spi_sync,
 *     chờ xong mới trả đủ count. Lỗi SPI thì trả lỗi, không trả thành công một phần.
 *   - Dữ liệu pixel RGB565 đã được app xếp byte cao trước, driver gửi nguyên trạng.
 *
 * Partial update (driver tự so sánh): app vẫn gửi cả khung. Driver giữ bản sao
 * khung đang hiển thị (shadow), so với khung mới và chỉ gửi các vùng khác nhau.
 * Khung giống hệt thì trả đủ count mà không phát SPI. Gửi lại cả khung khi:
 * khung đầu tiên sau mỗi lần open(), sau lỗi SPI, hoặc full_frame=1.
 *
 * Binding Device Tree: compatible "elt,st7789" (LOCKED). Tên các property còn lại
 * là PROPOSED, chờ duyệt ở G2 (xem README.md).
 *
 * Driver chỉ tạo /dev/project_lcd sau khi probe và khởi tạo panel thành công.
 * Khi unbind/rmmod: chặn mở mới, chờ khung đang gửi xong, tắt panel; fd còn mở
 * nhận ENODEV và dữ liệu được giữ tới khi fd cuối cùng đóng.
 */

#include <linux/bits.h>
#include <linux/delay.h>
#include <linux/fs.h>
#include <linux/gpio/consumer.h>
#include <linux/kref.h>
#include <linux/miscdevice.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/mod_devicetable.h>
#include <linux/mutex.h>
#include <linux/property.h>
#include <linux/slab.h>
#include <linux/spi/spi.h>
#include <linux/uaccess.h>

#define LCD_NAME "project_lcd"

/* Lệnh ST7789 dùng trong driver (datasheet ST7789, mục System Function Command) */
#define ST7789_SWRESET 0x01 /* reset mềm, chờ >= 120 ms */
#define ST7789_SLPIN   0x10 /* vào sleep */
#define ST7789_SLPOUT  0x11 /* ra khỏi sleep, chờ >= 120 ms */
#define ST7789_NORON   0x13 /* normal display mode */
#define ST7789_INVOFF  0x20
#define ST7789_INVON   0x21
#define ST7789_DISPOFF 0x28
#define ST7789_DISPON  0x29
#define ST7789_CASET   0x2A /* cột bắt đầu/kết thúc */
#define ST7789_RASET   0x2B /* hàng bắt đầu/kết thúc */
#define ST7789_RAMWR   0x2C /* ghi GRAM, sau lệnh này DC = data */
#define ST7789_MADCTL  0x36 /* hướng quét và thứ tự RGB/BGR */
#define ST7789_COLMOD  0x3A /* định dạng pixel */

#define ST7789_COLMOD_RGB565 0x55

/*
 * Mặc định theo giao ước: hướng ngang, khung dự kiến 320x240.
 * Panel ST7789 2,8 inch có ma trận gốc 240x320 (dọc), nên MADCTL mặc định
 * bật MV (đổi trục) và MX (lật cột) = 0x60 để có ảnh ngang.
 * Geometry còn TBD: kiểm trên panel thật rồi chỉnh qua Device Tree.
 */
#define LCD_DEFAULT_WIDTH  320
#define LCD_DEFAULT_HEIGHT 240
#define LCD_DEFAULT_MADCTL 0x60
#define LCD_MAX_DIM        320

/* Kích thước tối đa của một spi_transfer do driver tự chia */
#define LCD_MAX_CHUNK      (32 * 1024)

/*
 * Chi phí ước lượng (quy ra byte) cho mỗi vùng vẽ gửi thêm: 11 byte
 * CASET/RASET/RAMWR cộng thời gian đổi DC và khởi động các message SPI.
 * Hai vùng được gộp nếu phần pixel gửi thừa không vượt quá chi phí này.
 */
#define LCD_WINDOW_COST    256

static bool full_frame;
module_param(full_frame, bool, 0644);
MODULE_PARM_DESC(full_frame, "1 = luon gui ca khung, 0 = chi gui phan thay doi (mac dinh)");

static unsigned int last_bytes;
module_param(last_bytes, uint, 0444);
MODULE_PARM_DESC(last_bytes, "So byte pixel da gui qua SPI o lan write() gan nhat");

/* Vùng chữ nhật cần gửi, tính cả hai đầu mút */
struct lcd_rect {
	u32 x0, y0, x1, y1;
};

struct project_lcd {
	struct spi_device *spi;
	struct gpio_desc *dc;    /* 0 = command, 1 = data */
	struct gpio_desc *reset; /* tùy chọn, polarity theo DT */
	struct gpio_desc *bl;    /* tùy chọn, polarity theo DT */
	struct miscdevice misc;

	struct kref ref;         /* 1 của probe + 1 cho mỗi fd đang mở */
	struct mutex io_lock;    /* gửi từng khung theo thứ tự, bảo vệ online */
	unsigned long flags;     /* LCD_FLAG_OPEN: đã có writer */
	bool online;             /* false sau khi remove */

	u32 width;
	u32 height;
	u32 x_offset;
	u32 y_offset;
	u32 madctl;
	bool invert;

	u8 *frame;               /* khung mới từ app, RGB565 byte cao trước */
	u8 *shadow;              /* bản sao khung đang hiển thị trên panel */
	bool shadow_valid;       /* false: chưa chắc panel khớp shadow, phải gửi cả khung */
	size_t frame_size;       /* width * height * 2 */

	struct spi_transfer *xfers; /* mảng transfer dùng lại cho mỗi khung */
	unsigned int max_xfers;
	size_t chunk;            /* số byte tối đa mỗi transfer */
};

#define LCD_FLAG_OPEN 0

/* ------------------------------------------------------------------ */
/*  Vòng đời đối tượng                                                  */
/* ------------------------------------------------------------------ */

static void lcd_free(struct kref *ref)
{
	struct project_lcd *lcd = container_of(ref, struct project_lcd, ref);

	kvfree(lcd->frame);
	kvfree(lcd->shadow);
	kfree(lcd->xfers);
	kfree(lcd);
}

static inline struct project_lcd *file_to_lcd(struct file *file)
{
	/* misc_open() đã đặt private_data trỏ tới miscdevice */
	return container_of(file->private_data, struct project_lcd, misc);
}

/* ------------------------------------------------------------------ */
/*  Giao tiếp ST7789 qua SPI framework                                 */
/* ------------------------------------------------------------------ */

/*
 * Gửi một command kèm tham số. DC = 0 cho byte command, DC = 1 cho tham số.
 * spi_write_then_read() chép dữ liệu sang bộ đệm an toàn cho DMA nên dùng
 * được biến trên stack.
 */
static int lcd_cmd(struct project_lcd *lcd, u8 cmd, const u8 *data, size_t len)
{
	int ret;

	gpiod_set_value_cansleep(lcd->dc, 0);
	ret = spi_write_then_read(lcd->spi, &cmd, 1, NULL, 0);
	if (ret || !len)
		return ret;

	gpiod_set_value_cansleep(lcd->dc, 1);
	return spi_write_then_read(lcd->spi, data, len, NULL, 0);
}

static int lcd_set_window(struct project_lcd *lcd, const struct lcd_rect *r)
{
	u16 x0 = lcd->x_offset + r->x0;
	u16 x1 = lcd->x_offset + r->x1;
	u16 y0 = lcd->y_offset + r->y0;
	u16 y1 = lcd->y_offset + r->y1;
	u8 buf[4];
	int ret;

	buf[0] = x0 >> 8;
	buf[1] = x0 & 0xFF;
	buf[2] = x1 >> 8;
	buf[3] = x1 & 0xFF;
	ret = lcd_cmd(lcd, ST7789_CASET, buf, sizeof(buf));
	if (ret)
		return ret;

	buf[0] = y0 >> 8;
	buf[1] = y0 & 0xFF;
	buf[2] = y1 >> 8;
	buf[3] = y1 & 0xFF;
	ret = lcd_cmd(lcd, ST7789_RASET, buf, sizeof(buf));
	if (ret)
		return ret;

	return lcd_cmd(lcd, ST7789_RAMWR, NULL, 0);
}

/*
 * Gửi dữ liệu pixel. Gom nhiều spi_transfer vào một spi_message để CS
 * giữ tích cực trong suốt message, trong giới hạn transfer/message
 * của controller. Nếu khung lớn hơn giới hạn message thì chia nhiều message.
 */
static int lcd_send_pixels(struct project_lcd *lcd, const u8 *buf, size_t len)
{
	size_t max_msg = spi_max_message_size(lcd->spi);
	struct spi_message msg;
	unsigned int n;
	size_t msg_len, l;
	int ret;

	while (len) {
		spi_message_init(&msg);
		n = 0;
		msg_len = 0;

		while (len && n < lcd->max_xfers) {
			l = min(len, lcd->chunk);
			if (msg_len + l > max_msg)
				break;
			memset(&lcd->xfers[n], 0, sizeof(lcd->xfers[n]));
			lcd->xfers[n].tx_buf = buf;
			lcd->xfers[n].len = l;
			spi_message_add_tail(&lcd->xfers[n], &msg);
			n++;
			buf += l;
			len -= l;
			msg_len += l;
		}

		if (!n)
			return -EINVAL; /* không xảy ra vì chunk <= max_msg */

		ret = spi_sync(lcd->spi, &msg);
		if (ret)
			return ret;
	}
	return 0;
}

static size_t lcd_rect_bytes(const struct lcd_rect *r)
{
	return (size_t)(r->x1 - r->x0 + 1) * (r->y1 - r->y0 + 1) * 2;
}

/*
 * Tìm cột đầu và cột cuối khác nhau giữa frame và shadow ở hàng y.
 * Trả false nếu cả hàng giống nhau.
 */
static bool lcd_row_diff(const struct project_lcd *lcd, u32 y, struct lcd_rect *r)
{
	size_t stride = (size_t)lcd->width * 2;
	const u8 *a = lcd->frame + y * stride;
	const u8 *b = lcd->shadow + y * stride;
	u32 x0 = 0, x1 = lcd->width - 1;

	if (!memcmp(a, b, stride))
		return false;

	/* Hàng chắc chắn có pixel khác nên hai vòng lặp luôn dừng */
	while (a[x0 * 2] == b[x0 * 2] && a[x0 * 2 + 1] == b[x0 * 2 + 1])
		x0++;
	while (a[x1 * 2] == b[x1 * 2] && a[x1 * 2 + 1] == b[x1 * 2 + 1])
		x1--;

	r->x0 = x0;
	r->x1 = x1;
	r->y0 = y;
	r->y1 = y;
	return true;
}

/*
 * Gửi một vùng của frame rồi cập nhật shadow.
 *
 * Pixel của vùng được dồn liền nhau ngay trong frame, bắt đầu từ đầu hàng y0,
 * nên không cần thêm bộ đệm. Đích luôn đứng trước hoặc trùng nguồn và không ra
 * khỏi các hàng y0..y1, nên không ghi đè hàng của vùng khác chưa gửi.
 */
static int lcd_send_rect(struct project_lcd *lcd, const struct lcd_rect *r)
{
	size_t stride = (size_t)lcd->width * 2;
	size_t row_len = (size_t)(r->x1 - r->x0 + 1) * 2;
	u8 *dst = lcd->frame + r->y0 * stride;
	const u8 *start = dst;
	size_t off;
	u32 y;
	int ret;

	for (y = r->y0; y <= r->y1; y++) {
		off = y * stride + r->x0 * 2;
		memcpy(lcd->shadow + off, lcd->frame + off, row_len);
		memmove(dst, lcd->frame + off, row_len);
		dst += row_len;
	}

	ret = lcd_set_window(lcd, r);
	if (ret)
		return ret;

	gpiod_set_value_cansleep(lcd->dc, 1); /* từ đây là pixel data */
	return lcd_send_pixels(lcd, start, lcd_rect_bytes(r));
}

/*
 * Đưa frame ra panel: cả khung, hoặc chỉ các vùng khác shadow.
 * Gọi khi đã giữ io_lock. Nội dung frame không còn dùng được sau hàm này.
 */
static int lcd_update(struct project_lcd *lcd)
{
	struct lcd_rect cur, row, merged;
	bool partial = lcd->shadow_valid && !READ_ONCE(full_frame);
	bool have = false;
	size_t sent = 0;
	u32 y;
	int ret;

	/* Nếu lỗi giữa chừng thì cờ này còn false, lần sau sẽ gửi cả khung */
	lcd->shadow_valid = false;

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
			if (!have) {
				cur = row;
				have = true;
				continue;
			}

			merged.x0 = min(cur.x0, row.x0);
			merged.x1 = max(cur.x1, row.x1);
			merged.y0 = cur.y0;
			merged.y1 = y;
			if (lcd_rect_bytes(&merged) <= lcd_rect_bytes(&cur) +
						       lcd_rect_bytes(&row) +
						       LCD_WINDOW_COST) {
				cur = merged;
				continue;
			}

			ret = lcd_send_rect(lcd, &cur);
			if (ret)
				return ret;
			sent += lcd_rect_bytes(&cur);
			cur = row;
		}
	}

	if (have) {
		ret = lcd_send_rect(lcd, &cur);
		if (ret)
			return ret;
		sent += lcd_rect_bytes(&cur);
	}

	lcd->shadow_valid = true;
	WRITE_ONCE(last_bytes, sent);
	return 0;
}

static void lcd_backlight(struct project_lcd *lcd, bool on)
{
	if (lcd->bl)
		gpiod_set_value_cansleep(lcd->bl, on);
}

/* Reset và init panel. Delay theo datasheet ST7789 (SWRESET/SLPOUT >= 120 ms). */
static int lcd_panel_init(struct project_lcd *lcd)
{
	struct device *dev = &lcd->spi->dev;
	u8 val;
	int ret;

	if (lcd->reset) {
		gpiod_set_value_cansleep(lcd->reset, 1); /* assert theo polarity DT */
		usleep_range(20, 100);                   /* datasheet: >= 10 us */
		gpiod_set_value_cansleep(lcd->reset, 0);
		msleep(120);
	}

	ret = lcd_cmd(lcd, ST7789_SWRESET, NULL, 0);
	if (ret)
		goto fail;
	msleep(150);

	ret = lcd_cmd(lcd, ST7789_SLPOUT, NULL, 0);
	if (ret)
		goto fail;
	msleep(120);

	val = ST7789_COLMOD_RGB565;
	ret = lcd_cmd(lcd, ST7789_COLMOD, &val, 1);
	if (ret)
		goto fail;

	val = lcd->madctl;
	ret = lcd_cmd(lcd, ST7789_MADCTL, &val, 1);
	if (ret)
		goto fail;

	ret = lcd_cmd(lcd, lcd->invert ? ST7789_INVON : ST7789_INVOFF, NULL, 0);
	if (ret)
		goto fail;

	ret = lcd_cmd(lcd, ST7789_NORON, NULL, 0);
	if (ret)
		goto fail;
	usleep_range(10000, 11000);

	ret = lcd_cmd(lcd, ST7789_DISPON, NULL, 0);
	if (ret)
		goto fail;
	msleep(20);

	dev_info(dev, "panel init xong: MADCTL=0x%02x, invert=%d\n",
		 lcd->madctl, lcd->invert);
	return 0;

fail:
	dev_err(dev, "panel init loi: %d\n", ret);
	return ret;
}

/* ------------------------------------------------------------------ */
/*  file_operations của /dev/project_lcd                               */
/* ------------------------------------------------------------------ */

static int lcd_open(struct inode *inode, struct file *file)
{
	struct project_lcd *lcd = file_to_lcd(file);

	/* UAPI: chỉ mở O_WRONLY. Errno cho mode khác là PROPOSED (review M4+M5). */
	if ((file->f_flags & O_ACCMODE) != O_WRONLY)
		return -EINVAL;

	/* UAPI: chỉ một writer, lần mở cạnh tranh trả EBUSY */
	if (test_and_set_bit(LCD_FLAG_OPEN, &lcd->flags))
		return -EBUSY;

	/*
	 * misc_open() giữ misc_mtx trong lúc gọi hàm này, còn remove() gọi
	 * misc_deregister() trước khi bỏ tham chiếu của probe, nên lúc này
	 * tham chiếu của probe vẫn còn và kref_get an toàn.
	 */
	kref_get(&lcd->ref);

	/*
	 * Khung đầu tiên của mỗi phiên luôn gửi đủ, để mở lại app là xóa được
	 * pixel hỏng do nhiễu SPI. release() của phiên trước đã xong nên không
	 * còn write() nào chạy song song.
	 */
	lcd->shadow_valid = false;
	return nonseekable_open(inode, file);
}

static int lcd_release(struct inode *inode, struct file *file)
{
	struct project_lcd *lcd = file_to_lcd(file);

	clear_bit(LCD_FLAG_OPEN, &lcd->flags);
	kref_put(&lcd->ref, lcd_free);
	return 0;
}

static ssize_t lcd_write(struct file *file, const char __user *buf,
			 size_t count, loff_t *ppos)
{
	struct project_lcd *lcd = file_to_lcd(file);
	ssize_t ret;

	/* L04: count = 0 trả 0 và không phát SPI, kể cả command */
	if (count == 0)
		return 0;

	/* Không tích lũy khung thiếu: kích thước dương sai là EINVAL */
	if (count != lcd->frame_size)
		return -EINVAL;

	if (mutex_lock_interruptible(&lcd->io_lock))
		return -EINTR;

	if (!lcd->online) {
		ret = -ENODEV;
		goto out;
	}

	/* Copy đủ cả khung trước khi phát SPI. Copy lỗi thì không phát SPI. */
	if (copy_from_user(lcd->frame, buf, count)) {
		ret = -EFAULT;
		goto out;
	}

	/* spi_sync chờ truyền xong. Lỗi SPI thì trả lỗi, không trả một phần. */
	ret = lcd_update(lcd);
	if (ret) {
		dev_err_ratelimited(&lcd->spi->dev, "gui khung loi: %zd\n", ret);
		goto out;
	}
	ret = count;
out:
	mutex_unlock(&lcd->io_lock);
	return ret;
}

static const struct file_operations lcd_fops = {
	.owner   = THIS_MODULE,
	.open    = lcd_open,
	.release = lcd_release,
	.write   = lcd_write,
};

/* ------------------------------------------------------------------ */
/*  Probe / remove                                                      */
/* ------------------------------------------------------------------ */

static int lcd_read_dt(struct project_lcd *lcd)
{
	struct device *dev = &lcd->spi->dev;

	lcd->width = LCD_DEFAULT_WIDTH;
	lcd->height = LCD_DEFAULT_HEIGHT;
	lcd->madctl = LCD_DEFAULT_MADCTL;

	/* Tên property PROPOSED, chốt ở G2 cùng M1/M3 */
	device_property_read_u32(dev, "width", &lcd->width);
	device_property_read_u32(dev, "height", &lcd->height);
	device_property_read_u32(dev, "x-offset", &lcd->x_offset);
	device_property_read_u32(dev, "y-offset", &lcd->y_offset);
	device_property_read_u32(dev, "madctl", &lcd->madctl);
	lcd->invert = device_property_read_bool(dev, "invert-colors");

	if (!lcd->width || !lcd->height ||
	    lcd->width > LCD_MAX_DIM || lcd->height > LCD_MAX_DIM ||
	    lcd->x_offset + lcd->width > LCD_MAX_DIM ||
	    lcd->y_offset + lcd->height > LCD_MAX_DIM ||
	    lcd->madctl > 0xFF)
		return dev_err_probe(dev, -EINVAL,
				     "geometry khong hop le %ux%u+%u+%u madctl=0x%x\n",
				     lcd->width, lcd->height, lcd->x_offset,
				     lcd->y_offset, lcd->madctl);
	return 0;
}

static int lcd_probe(struct spi_device *spi)
{
	struct device *dev = &spi->dev;
	struct project_lcd *lcd;
	size_t chunk;
	int ret;

	lcd = kzalloc(sizeof(*lcd), GFP_KERNEL);
	if (!lcd)
		return -ENOMEM;
	kref_init(&lcd->ref);
	mutex_init(&lcd->io_lock);
	lcd->spi = spi;

	ret = lcd_read_dt(lcd);
	if (ret)
		goto err_put;

	/* GPIO qua descriptor, polarity do DT quyết định */
	lcd->dc = devm_gpiod_get(dev, "dc", GPIOD_OUT_LOW);
	if (IS_ERR(lcd->dc)) {
		ret = dev_err_probe(dev, PTR_ERR(lcd->dc), "thieu dc-gpios\n");
		goto err_put;
	}
	lcd->reset = devm_gpiod_get_optional(dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(lcd->reset)) {
		ret = dev_err_probe(dev, PTR_ERR(lcd->reset), "loi reset-gpios\n");
		goto err_put;
	}
	lcd->bl = devm_gpiod_get_optional(dev, "backlight", GPIOD_OUT_LOW);
	if (IS_ERR(lcd->bl)) {
		ret = dev_err_probe(dev, PTR_ERR(lcd->bl), "loi backlight-gpios\n");
		goto err_put;
	}

	/* SPI mode và tần số lấy từ DT (spi-cpol/spi-cpha, spi-max-frequency) */
	spi->bits_per_word = 8;
	ret = spi_setup(spi);
	if (ret) {
		dev_err_probe(dev, ret, "spi_setup loi\n");
		goto err_put;
	}

	lcd->frame_size = (size_t)lcd->width * lcd->height * 2;
	lcd->frame = kvzalloc(lcd->frame_size, GFP_KERNEL);
	lcd->shadow = kvzalloc(lcd->frame_size, GFP_KERNEL);
	if (!lcd->frame || !lcd->shadow) {
		ret = -ENOMEM;
		goto err_put;
	}

	chunk = min3(spi_max_transfer_size(spi), spi_max_message_size(spi),
		     (size_t)LCD_MAX_CHUNK);
	chunk &= ~(size_t)1; /* giữ trọn pixel 2 byte trong mỗi transfer */
	if (chunk < 2) {
		ret = -EINVAL;
		goto err_put;
	}
	lcd->chunk = chunk;
	lcd->max_xfers = DIV_ROUND_UP(lcd->frame_size, chunk);
	lcd->xfers = kcalloc(lcd->max_xfers, sizeof(*lcd->xfers), GFP_KERNEL);
	if (!lcd->xfers) {
		ret = -ENOMEM;
		goto err_put;
	}

	ret = lcd_panel_init(lcd);
	if (ret)
		goto err_put;

	/* Xóa GRAM về đen trước khi bật đèn nền */
	ret = lcd_update(lcd);
	if (ret) {
		dev_err(dev, "xoa man hinh loi: %d\n", ret);
		goto err_put;
	}
	lcd_backlight(lcd, true); /* P0: giữ BL luôn bật */

	lcd->online = true;
	spi_set_drvdata(spi, lcd);

	/* Chỉ công bố device node sau khi panel sẵn sàng */
	lcd->misc.minor = MISC_DYNAMIC_MINOR;
	lcd->misc.name = LCD_NAME;
	lcd->misc.fops = &lcd_fops;
	lcd->misc.parent = dev;
	ret = misc_register(&lcd->misc);
	if (ret) {
		dev_err(dev, "misc_register loi: %d\n", ret);
		lcd_backlight(lcd, false);
		goto err_put;
	}

	dev_info(dev, "/dev/%s san sang: %ux%u RGB565, %zu byte/khung, SPI %u Hz mode %u, chunk %zu, partial update\n",
		 LCD_NAME, lcd->width, lcd->height, lcd->frame_size,
		 spi->max_speed_hz, (unsigned int)(spi->mode & SPI_MODE_X_MASK), lcd->chunk);
	return 0;

err_put:
	kref_put(&lcd->ref, lcd_free);
	return ret;
}

static void lcd_remove(struct spi_device *spi)
{
	struct project_lcd *lcd = spi_get_drvdata(spi);

	/* 1. Chặn mở mới. Sau hàm này không còn open() nào đang chạy. */
	misc_deregister(&lcd->misc);

	/* 2. Chờ khung đang gửi xong, đánh dấu offline, đưa panel về trạng thái an toàn */
	mutex_lock(&lcd->io_lock);
	lcd->online = false;
	lcd_backlight(lcd, false);
	lcd_cmd(lcd, ST7789_DISPOFF, NULL, 0);
	lcd_cmd(lcd, ST7789_SLPIN, NULL, 0);
	mutex_unlock(&lcd->io_lock);

	/* 3. Bỏ tham chiếu của probe. Bộ nhớ được giải phóng khi fd cuối đóng. */
	kref_put(&lcd->ref, lcd_free);
	dev_info(&spi->dev, "offline\n");
}

static const struct of_device_id lcd_of_match[] = {
	{ .compatible = "elt,st7789" }, /* LOCKED */
	{ }
};
MODULE_DEVICE_TABLE(of, lcd_of_match);

static const struct spi_device_id lcd_spi_id[] = {
	{ "st7789" },
	{ }
};
MODULE_DEVICE_TABLE(spi, lcd_spi_id);

static struct spi_driver lcd_driver = {
	.driver = {
		.name           = LCD_NAME,
		.of_match_table = lcd_of_match,
	},
	.probe    = lcd_probe,
	.remove   = lcd_remove,
	.id_table = lcd_spi_id,
};
module_spi_driver(lcd_driver);

MODULE_AUTHOR("M4 - Embedded Linux Terminal");
MODULE_DESCRIPTION("ST7789 SPI LCD driver, UAPI-LCD v1 (/dev/project_lcd)");
MODULE_VERSION("1.1");
MODULE_LICENSE("GPL");
