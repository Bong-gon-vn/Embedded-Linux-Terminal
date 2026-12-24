#ifndef M5_COUNTDOWN_H
#define M5_COUNTDOWN_H
#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    COUNTDOWN_HOURS,
    COUNTDOWN_MINUTES,
    COUNTDOWN_SECONDS
} CountdownField;

typedef struct {uint64_t remaining,end;int running;} Countdown;
void cd_toggle(Countdown*c,uint64_t now);
void cd_reset(Countdown*c,uint64_t seconds);
uint64_t cd_value(const Countdown*c,uint64_t now);
uint64_t cd_seconds(const Countdown *countdown, uint64_t now);
void cd_adjust(Countdown *countdown, uint64_t now, CountdownField field, bool increase);
#endif
