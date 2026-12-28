#ifndef M5_STOPWATCH_H
#define M5_STOPWATCH_H
#include <stdint.h>
typedef struct {uint64_t elapsed,start;int running;} Stopwatch;
void sw_toggle(Stopwatch*s,uint64_t now);
void sw_reset(Stopwatch*s);
uint64_t sw_value(const Stopwatch*s,uint64_t now);
#endif
