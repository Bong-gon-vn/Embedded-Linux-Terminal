#include "graphics.h"
#include "framebuffer.h"
#include <stdlib.h>
void gfx_pixel(int x,int y,uint16_t c){fb_set_pixel(x,y,c);}
void gfx_line(int x0,int y0,int x1,int y1,uint16_t c){int dx=abs(x1-x0),sx=x0<x1?1:-1,dy=-abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;for(;;){gfx_pixel(x0,y0,c);if(x0==x1&&y0==y1)break;int e2=2*err;if(e2>=dy){err+=dy;x0+=sx;}if(e2<=dx){err+=dx;y0+=sy;}}}
void gfx_rect(int x,int y,int w,int h,uint16_t c){if(w<=0||h<=0)return;gfx_line(x,y,x+w-1,y,c);gfx_line(x,y+h-1,x+w-1,y+h-1,c);gfx_line(x,y,x,y+h-1,c);gfx_line(x+w-1,y,x+w-1,y+h-1,c);}
void gfx_fill_rect(int x,int y,int w,int h,uint16_t c){fb_fill_rect(x,y,w,h,c);}
void gfx_circle(int cx,int cy,int r,uint16_t c){if(r<0)return;int x=r,y=0,err=1-r;while(x>=y){gfx_pixel(cx+x,cy+y,c);gfx_pixel(cx+y,cy+x,c);gfx_pixel(cx-y,cy+x,c);gfx_pixel(cx-x,cy+y,c);gfx_pixel(cx-x,cy-y,c);gfx_pixel(cx-y,cy-x,c);gfx_pixel(cx+y,cy-x,c);gfx_pixel(cx+x,cy-y,c);y++;if(err<0)err+=2*y+1;else{x--;err+=2*(y-x)+1;}}}
void gfx_fill_circle(int cx,int cy,int r,uint16_t c){for(int y=-r;y<=r;y++){int x=0;while((x+1)*(x+1)+y*y<=r*r)x++;gfx_line(cx-x,cy+y,cx+x,cy+y,c);}}
