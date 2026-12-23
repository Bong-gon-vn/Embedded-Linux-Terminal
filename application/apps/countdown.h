#ifndef M5_COUNTDOWN_H
#define M5_COUNTDOWN_H
#include <stdint.h>
typedef struct {uint64_t remaining,end;int running;} Countdown;
void cd_toggle(Countdown*c,uint64_t now);
void cd_reset(Countdown*c,uint64_t seconds);
uint64_t cd_value(const Countdown*c,uint64_t now);
#endif
