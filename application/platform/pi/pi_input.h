#ifndef M5_PI_INPUT_H
#define M5_PI_INPUT_H
int pi_input_open(const char *path);
int pi_input_read(int fd,unsigned char *keys);
#endif
