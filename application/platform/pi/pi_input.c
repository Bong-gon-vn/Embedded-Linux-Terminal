#include "pi_input.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
int pi_input_open(const char*path){return open(path,O_RDONLY|O_NONBLOCK|O_CLOEXEC);}
int pi_input_read(int fd,unsigned char*keys){unsigned char v=0;ssize_t n=read(fd,&v,1);if(n==1){*keys=v&0x3f;return 0;}if(n<0&&(errno==EAGAIN||errno==EWOULDBLOCK||errno==EINTR))return 1;if(n==0)return 1;return -1;}
