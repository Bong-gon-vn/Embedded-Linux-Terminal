#include "framebuffer.h"
uint16_t framebuffer[SCREEN_WIDTH * SCREEN_HEIGHT];
void fb_clear(uint16_t color) { for (int i=0;i<SCREEN_WIDTH*SCREEN_HEIGHT;i++) framebuffer[i]=color; }
void fb_set_pixel(int x,int y,uint16_t c) { if(x>=0&&x<SCREEN_WIDTH&&y>=0&&y<SCREEN_HEIGHT) framebuffer[y*SCREEN_WIDTH+x]=c; }
void fb_fill_rect(int x,int y,int w,int h,uint16_t c) { if(w<=0||h<=0)return; int x0=x<0?0:x, y0=y<0?0:y, x1=x+w>SCREEN_WIDTH?SCREEN_WIDTH:x+w, y1=y+h>SCREEN_HEIGHT?SCREEN_HEIGHT:y+h; for(int yy=y0;yy<y1;yy++)for(int xx=x0;xx<x1;xx++)fb_set_pixel(xx,yy,c); }
