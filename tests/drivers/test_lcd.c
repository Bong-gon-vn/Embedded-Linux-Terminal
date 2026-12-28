/*
 * test_lcd.c - Chương trình thử độc lập LCD Driver (M4)
 *
 * Kiểm theo docs/phase0/11_TEST_PLAN.md:
 *   L02  colors   tô đỏ/xanh lá/xanh dương/trắng/đen        (kiểm bằng mắt, chụp ảnh)
 *   L03  pattern  bốn góc, viền, ô bàn cờ, bốn góc phần tư (kiểm hướng và offset)
 *   L04  errors   write 0 byte, sai kích thước, copy lỗi, khung hợp lệ
 *   L05  bench    gửi nhiều khung liên tiếp, đo thời gian mỗi khung
 *        partial  đo khung đổi toàn bộ / đổi ít / không đổi (driver chỉ gửi phần khác)
 *   L06  busy     lần mở thứ hai trả EBUSY
 *
 * Dừng app/service đang mở /dev/project_lcd trước khi chạy (thiết bị chỉ cho một writer).
 *
 * Build chéo:
 *   aarch64-linux-gnu-gcc -std=c17 -O2 -Wall -Wextra -o test_lcd test_lcd.c
 *
 * Cách chạy:
 *   ./test_lcd                       # chạy tất cả, khung 320x240
 *   ./test_lcd -W 240 -H 320 pattern # geometry khác, chỉ chạy L03
 *   ./test_lcd -n 200 bench          # đo 200 khung
 *   Tùy chọn: -d <device> -W <width> -H <height> -n <số khung> -s <giây chờ>
 *
 * Mã thoát: 0 nếu không có bước FAIL.
 */
#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define RGB565(r, g, b) \
	((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3)))

#define C_BLACK   RGB565(0, 0, 0)
#define C_WHITE   RGB565(255, 255, 255)
#define C_RED     RGB565(255, 0, 0)
#define C_GREEN   RGB565(0, 255, 0)
#define C_BLUE    RGB565(0, 0, 255)
#define C_YELLOW  RGB565(255, 255, 0)
#define C_CYAN    RGB565(0, 255, 255)
#define C_MAGENTA RGB565(255, 0, 255)
#define C_GRAY    RGB565(96, 96, 96)

static const char *dev_path = "/dev/project_lcd";
static unsigned int width = 320;
static unsigned int height = 240;
static unsigned int bench_frames = 100;
static unsigned int pause_s = 2;
static int failures;

static uint8_t *frame;
static size_t frame_size;

static void result(int ok, const char *id, const char *msg)
{
	printf("[%s] %-4s %s\n", ok ? "PASS" : "FAIL", id, msg);
	if (!ok)
		failures++;
}

/* UAPI: mỗi pixel RGB565 gửi byte cao trước, độc lập với endian của CPU */
static void put_px(unsigned int x, unsigned int y, uint16_t c)
{
	size_t i = ((size_t)y * width + x) * 2;

	frame[i] = c >> 8;
	frame[i + 1] = c & 0xFF;
}

static void fill(uint16_t c)
{
	for (unsigned int y = 0; y < height; y++)
		for (unsigned int x = 0; x < width; x++)
			put_px(x, y, c);
}

static void rect(unsigned int x0, unsigned int y0, unsigned int w,
		 unsigned int h, uint16_t c)
{
	for (unsigned int y = y0; y < y0 + h && y < height; y++)
		for (unsigned int x = x0; x < x0 + w && x < width; x++)
			put_px(x, y, c);
}

/* Gửi một khung bằng đúng một lần write(), trả 1 nếu thành công */
static int send_frame(int fd)
{
	ssize_t n = write(fd, frame, frame_size);

	if (n != (ssize_t)frame_size) {
		printf("       write tra %zd, errno %d (%s)\n", n, errno, strerror(errno));
		return 0;
	}
	return 1;
}

static int open_lcd(void)
{
	int fd = open(dev_path, O_WRONLY | O_CLOEXEC);

	if (fd < 0)
		printf("       open %s loi: %s\n", dev_path, strerror(errno));
	return fd;
}

/* ---------------- L06: một writer, chế độ mở ---------------- */
static void test_busy(void)
{
	int fd1, fd2;

	fd1 = open_lcd();
	result(fd1 >= 0, "L06", "mo O_WRONLY | O_CLOEXEC lan thu nhat");
	if (fd1 < 0)
		return;

	fd2 = open(dev_path, O_WRONLY | O_CLOEXEC);
	result(fd2 < 0 && errno == EBUSY, "L06", "mo lan thu hai tra EBUSY");
	if (fd2 >= 0)
		close(fd2);

	close(fd1);

	fd2 = open_lcd();
	result(fd2 >= 0, "L06", "mo lai sau khi dong fd truoc");
	if (fd2 >= 0)
		close(fd2);

	/* UAPI chỉ mở O_WRONLY. Errno cụ thể đang PROPOSED nên chỉ kiểm bị từ chối. */
	fd2 = open(dev_path, O_RDWR | O_CLOEXEC);
	result(fd2 < 0, "L06", "mo O_RDWR bi tu choi");
	if (fd2 >= 0)
		close(fd2);
}

/* ---------------- L04: kích thước và copy lỗi ---------------- */
static void test_errors(void)
{
	ssize_t n;
	int fd = open_lcd();

	if (fd < 0) {
		result(0, "L04", "khong mo duoc thiet bi");
		return;
	}

	fill(C_GRAY);
	result(send_frame(fd), "L04", "khung hop le truoc ca zero-length");

	/* Zero-length: phải trả 0. Việc không có SPI cần kiểm bằng logic analyzer. */
	n = write(fd, frame, 0);
	result(n == 0, "L04", "write 0 byte tra 0 (kiem them SPI bang logic analyzer)");

	n = write(fd, frame, frame_size - 2);
	result(n < 0 && errno == EINVAL, "L04", "khung thieu 2 byte tra EINVAL");

	n = write(fd, frame, 1);
	result(n < 0 && errno == EINVAL, "L04", "ghi 1 byte tra EINVAL");

	{
		uint8_t *big = malloc(frame_size + 2);

		if (big) {
			memcpy(big, frame, frame_size);
			n = write(fd, big, frame_size + 2);
			result(n < 0 && errno == EINVAL, "L04", "khung du 2 byte tra EINVAL");
			free(big);
		}
	}

	/* Địa chỉ không hợp lệ trong user space: copy_from_user lỗi */
	n = write(fd, (const void *)(uintptr_t)16, frame_size);
	result(n < 0 && errno == EFAULT, "L04", "dia chi sai tra EFAULT");

	/* Sau các lỗi trên, khung hợp lệ vẫn phải gửi được */
	fill(C_GRAY);
	result(send_frame(fd), "L04", "khung hop le sau cac ca loi tra du so byte");

	close(fd);
}

/* ---------------- L02: màu cơ bản ---------------- */
static void test_colors(void)
{
	static const struct { const char *name; uint16_t c; } colors[] = {
		{ "do",         C_RED },
		{ "xanh la",    C_GREEN },
		{ "xanh duong", C_BLUE },
		{ "trang",      C_WHITE },
		{ "den",        C_BLACK },
	};
	char msg[64];
	int fd = open_lcd();

	if (fd < 0) {
		result(0, "L02", "khong mo duoc thiet bi");
		return;
	}

	for (size_t i = 0; i < sizeof(colors) / sizeof(colors[0]); i++) {
		fill(colors[i].c);
		snprintf(msg, sizeof(msg), "to mau %s (0x%04X) - kiem bang mat",
			 colors[i].name, colors[i].c);
		result(send_frame(fd), "L02", msg);
		sleep(pause_s);
	}
	close(fd);
}

/* ---------------- L03: hướng, góc và offset ---------------- */
static void test_pattern(void)
{
	unsigned int m = (width < height ? width : height) / 8; /* cạnh ô góc */
	unsigned int cw = width / 2, ch = height / 2;
	int fd = open_lcd();

	if (fd < 0) {
		result(0, "L03", "khong mo duoc thiet bi");
		return;
	}

	/* Hình 1: bốn góc phần tư */
	rect(0, 0, cw, ch, C_RED);
	rect(cw, 0, width - cw, ch, C_GREEN);
	rect(0, ch, cw, height - ch, C_BLUE);
	rect(cw, ch, width - cw, height - ch, C_WHITE);
	result(send_frame(fd), "L03",
	       "goc phan tu: tren-trai DO, tren-phai XANH LA, duoi-trai XANH DUONG, duoi-phai TRANG");
	sleep(pause_s * 2);

	/* Hình 2: nền đen, viền vàng 1 pixel, ô màu ở bốn góc, bàn cờ ở giữa */
	fill(C_BLACK);
	rect(0, 0, width, 1, C_YELLOW);
	rect(0, height - 1, width, 1, C_YELLOW);
	rect(0, 0, 1, height, C_YELLOW);
	rect(width - 1, 0, 1, height, C_YELLOW);
	rect(1, 1, m, m, C_RED);                              /* (0,0) */
	rect(width - 1 - m, 1, m, m, C_GREEN);                /* (W-1,0) */
	rect(1, height - 1 - m, m, m, C_BLUE);                /* (0,H-1) */
	rect(width - 1 - m, height - 1 - m, m, m, C_MAGENTA); /* (W-1,H-1) */
	for (unsigned int y = ch - 2 * m; y < ch + 2 * m; y++)
		for (unsigned int x = cw - 2 * m; x < cw + 2 * m; x++)
			put_px(x, y, (((x / 8) + (y / 8)) & 1) ? C_WHITE : C_CYAN);
	result(send_frame(fd), "L03",
	       "vien vang du 4 canh; goc DO/XANH LA/XANH DUONG/TIM theo chieu kim dong ho tu tren-trai");
	printf("       Kiem: vien vang khong mat canh nao (sai offset), khong co soc rac o mep,\n"
	       "       o DO o tren-trai (sai huong neu khac), mau khong bi dao (sai RGB/BGR/invert).\n");
	sleep(pause_s * 2);
	close(fd);
}

/* ---------------- L05: nhiều khung, đo thời gian ---------------- */
static double now_s(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec + ts.tv_nsec / 1e9;
}

static void test_bench(void)
{
	double t0, t1, dt, min = 1e9, max = 0, total = 0;
	unsigned int ok = 0;
	int fd = open_lcd();

	if (fd < 0) {
		result(0, "L05", "khong mo duoc thiet bi");
		return;
	}

	for (unsigned int i = 0; i < bench_frames; i++) {
		fill((i & 1) ? C_BLUE : C_RED);
		t0 = now_s();
		if (send_frame(fd))
			ok++;
		t1 = now_s();
		dt = t1 - t0;
		total += dt;
		if (dt < min)
			min = dt;
		if (dt > max)
			max = dt;
	}
	close(fd);

	result(ok == bench_frames, "L05", "gui lien tiep tat ca khung thanh cong");
	if (ok) {
		double avg = total / bench_frames;

		printf("       %u khung %ux%u (%zu byte): trung binh %.2f ms, min %.2f ms, max %.2f ms\n",
		       bench_frames, width, height, frame_size, avg * 1e3, min * 1e3, max * 1e3);
		printf("       ~%.1f khung/s, ~%.2f Mbit/s du lieu pixel (do tu user space, gom ca copy)\n",
		       1.0 / avg, frame_size * 8.0 / avg / 1e6);
		printf("       Ghi lai cung SPI clock (dmesg), kernel, board de lam bang chung L05.\n");
	}
}

/* ---------------- Partial update ---------------- */
static double timed_send(int fd, int *ok)
{
	double t0 = now_s();

	if (!send_frame(fd))
		*ok = 0;
	return (now_s() - t0) * 1e3;
}

static void test_partial(void)
{
	const unsigned int box = 24, steps = 20;
	double t_full, t_same, t_move = 0;
	int ok = 1;
	int fd = open_lcd();

	if (fd < 0) {
		result(0, "PART", "khong mo duoc thiet bi");
		return;
	}
	if (width < box * 4 || height < box * 2) {
		printf("[SKIP] PART khung qua nho\n");
		close(fd);
		return;
	}

	fill(C_BLUE);
	timed_send(fd, &ok);            /* khung đầu sau open(): luôn gửi đủ */
	fill(C_BLACK);
	t_full = timed_send(fd, &ok);   /* mọi pixel đều đổi */
	t_same = timed_send(fd, &ok);   /* không pixel nào đổi */

	/* Ô vàng chạy ngang giữa màn hình, chỉ đổi vùng quanh ô */
	for (unsigned int i = 0; i < steps; i++) {
		fill(C_BLACK);
		rect(i * (width - box) / (steps - 1), (height - box) / 2, box, box, C_YELLOW);
		t_move += timed_send(fd, &ok);
	}
	t_move /= steps;
	close(fd);

	result(ok, "PART", "o vang chay ngang - kiem bang mat: khong de lai vet");
	printf("       doi ca khung %.2f ms | doi 1 o nho %.2f ms | khong doi %.2f ms\n",
	       t_full, t_move, t_same);
}

static void usage(const char *prog)
{
	fprintf(stderr,
		"Cach dung: %s [-d dev] [-W width] [-H height] [-n frames] [-s giay] [busy|errors|colors|pattern|bench|partial|all]...\n",
		prog);
}

int main(int argc, char **argv)
{
	int opt, run_all = 1;
	int do_busy = 0, do_errors = 0, do_colors = 0, do_pattern = 0, do_bench = 0, do_partial = 0;

	while ((opt = getopt(argc, argv, "d:W:H:n:s:h")) != -1) {
		switch (opt) {
		case 'd': dev_path = optarg; break;
		case 'W': width = strtoul(optarg, NULL, 0); break;
		case 'H': height = strtoul(optarg, NULL, 0); break;
		case 'n': bench_frames = strtoul(optarg, NULL, 0); break;
		case 's': pause_s = strtoul(optarg, NULL, 0); break;
		default:  usage(argv[0]); return 2;
		}
	}
	for (int i = optind; i < argc; i++) {
		run_all = 0;
		if (!strcmp(argv[i], "busy"))         do_busy = 1;
		else if (!strcmp(argv[i], "errors"))  do_errors = 1;
		else if (!strcmp(argv[i], "colors"))  do_colors = 1;
		else if (!strcmp(argv[i], "pattern")) do_pattern = 1;
		else if (!strcmp(argv[i], "bench"))   do_bench = 1;
		else if (!strcmp(argv[i], "partial")) do_partial = 1;
		else if (!strcmp(argv[i], "all"))     run_all = 1;
		else { usage(argv[0]); return 2; }
	}
	if (run_all)
		do_busy = do_errors = do_colors = do_pattern = do_bench = do_partial = 1;

	if (width == 0 || height == 0 || width > 320 || height > 320 || bench_frames == 0) {
		usage(argv[0]);
		return 2;
	}

	frame_size = (size_t)width * height * 2;
	frame = malloc(frame_size);
	if (!frame) {
		perror("malloc");
		return 1;
	}

	printf("Thiet bi %s, khung %ux%u RGB565 = %zu byte\n\n", dev_path, width, height, frame_size);

	if (do_busy)    test_busy();
	if (do_errors)  test_errors();
	if (do_colors)  test_colors();
	if (do_pattern) test_pattern();
	if (do_bench)   test_bench();
	if (do_partial) test_partial();

	free(frame);
	printf("\n%s: %d buoc FAIL\n", failures ? "KET QUA FAIL" : "KET QUA PASS", failures);
	return failures ? 1 : 0;
}
