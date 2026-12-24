#ifndef M5_GRAPHICS_H
#define M5_GRAPHICS_H

#include <stdint.h>

void gfx_pixel(int x, int y, uint16_t color);
void gfx_line(int x0, int y0, int x1, int y1, uint16_t color);
void gfx_rect(int x, int y, int width, int height, uint16_t color);
void gfx_fill_rect(int x, int y, int width, int height, uint16_t color);
void gfx_circle(int cx, int cy, int radius, uint16_t color);
void gfx_fill_circle(int cx, int cy, int radius, uint16_t color);
void gfx_round_rect(int x, int y, int width, int height, int radius, uint16_t color);
void gfx_fill_round_rect(int x, int y, int width, int height, int radius, uint16_t color);

#endif
