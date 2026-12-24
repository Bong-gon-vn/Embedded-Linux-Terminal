#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>
#include "../../core/app.h"
#include "../../graphics/framebuffer.h"
#include "pi_display.h"
#include "pi_input.h"
static uint64_t monotonic_ms(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t)!=0)return 0;return (uint64_t)t.tv_sec*1000u+(uint64_t)t.tv_nsec/1000000u;}
int main(void){int lcd=pi_display_open("/dev/project_lcd");if(lcd<0){perror("open /dev/project_lcd");return 1;}int buttons=pi_input_open("/dev/project_buttons");if(buttons<0){perror("open /dev/project_buttons");close(lcd);return 1;}app_init();for(;;){unsigned char keys=0;int rc=pi_input_read(buttons,&keys);if(rc<0){perror("read /dev/project_buttons");break;}AppInput in={keys,monotonic_ms()};app_update(in);app_render();if(pi_display_present(lcd,framebuffer)<0){perror("write /dev/project_lcd");break;}struct timespec delay={0,16000000};nanosleep(&delay,NULL);}close(buttons);close(lcd);return 1;}
