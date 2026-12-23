#include "countdown.h"
void cd_reset(Countdown*c,uint64_t s){c->remaining=s*1000;c->end=0;c->running=0;}
uint64_t cd_value(const Countdown*c,uint64_t n){return c->running?(n>=c->end?0:c->end-n):c->remaining;}
void cd_toggle(Countdown*c,uint64_t n){if(c->running){c->remaining=cd_value(c,n);c->running=0;}else if(c->remaining){c->end=n+c->remaining;c->running=1;}}
