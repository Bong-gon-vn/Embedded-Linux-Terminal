#ifndef M5_FONT_H
#define M5_FONT_H
#include <stdint.h>
void font_char(int x,int y,char ch,uint16_t color,int scale);
void font_text(int x,int y,const char *s,uint16_t color,int scale);
int font_width(const char *s,int scale);
#endif
