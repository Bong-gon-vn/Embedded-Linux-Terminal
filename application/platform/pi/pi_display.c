#include "pi_display.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdint.h>
#include "../../graphics/framebuffer.h"
int pi_display_open(const char *path){return open(path,O_WRONLY|O_CLOEXEC);}
int pi_display_present(int fd,const unsigned short*p){const uint8_t*b=(const uint8_t*)p;uint8_t out[SCREEN_WIDTH*SCREEN_HEIGHT*2];for(int i=0;i<SCREEN_WIDTH*SCREEN_HEIGHT;i++){out[2*i]=(uint8_t)(p[i]>>8);out[2*i+1]=(uint8_t)p[i];}size_t total=sizeof out,off=0;(void)b;while(off<total){ssize_t n=write(fd,out+off,total-off);if(n<0){if(errno==EINTR)continue;return -1;}if(n==0){errno=EIO;return -1;}off+=(size_t)n;}return 0;}
