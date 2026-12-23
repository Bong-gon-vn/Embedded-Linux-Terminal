#include "stopwatch.h"
void sw_toggle(Stopwatch*s,uint64_t n){if(s->running){s->elapsed+=n-s->start;s->running=0;}else{s->start=n;s->running=1;}}
void sw_reset(Stopwatch*s){s->elapsed=0;s->running=0;s->start=0;}
uint64_t sw_value(const Stopwatch*s,uint64_t n){return s->elapsed+(s->running?n-s->start:0);}
