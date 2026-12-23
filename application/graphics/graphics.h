#ifndef M5_GRAPHICS_H
#define M5_GRAPHICS_H
#include <stdint.h>
void gfx_pixel(int x,int y,uint16_t c);
void gfx_line(int x0,int y0,int x1,int y1,uint16_t c);
void gfx_rect(int x,int y,int w,int h,uint16_t c);
void gfx_fill_rect(int x,int y,int w,int h,uint16_t c);
void gfx_circle(int cx,int cy,int r,uint16_t c);
void gfx_fill_circle(int cx,int cy,int r,uint16_t c);
#endif
