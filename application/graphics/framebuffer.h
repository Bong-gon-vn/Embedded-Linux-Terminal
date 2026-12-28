#ifndef M5_FRAMEBUFFER_H
#define M5_FRAMEBUFFER_H
#include <stdint.h>
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
extern uint16_t framebuffer[SCREEN_WIDTH * SCREEN_HEIGHT];
void fb_clear(uint16_t color);
void fb_set_pixel(int x, int y, uint16_t color);
void fb_fill_rect(int x, int y, int w, int h, uint16_t color);
#endif
