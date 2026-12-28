#ifndef M5_PI_DISPLAY_H
#define M5_PI_DISPLAY_H
int pi_display_open(const char *path);
int pi_display_present(int fd,const unsigned short *pixels);
#endif
