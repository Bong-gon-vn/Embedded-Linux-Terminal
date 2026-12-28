#include "countdown.h"
void cd_reset(Countdown*c,uint64_t s){c->remaining=s*1000;c->end=0;c->running=0;}
uint64_t cd_value(const Countdown*c,uint64_t n){return c->running?(n>=c->end?0:c->end-n):c->remaining;}
void cd_toggle(Countdown*c,uint64_t n){if(c->running){c->remaining=cd_value(c,n);c->running=0;}else if(c->remaining){c->end=n+c->remaining;c->running=1;}}

uint64_t cd_seconds(const Countdown *countdown, uint64_t now)
{
    uint64_t remaining = cd_value(countdown, now);
    return remaining / 1000 + (remaining % 1000 != 0);
}

void cd_adjust(Countdown *countdown, uint64_t now, CountdownField field, bool increase)
{
    static const uint64_t units[] = {
        [COUNTDOWN_HOURS] = 3600,
        [COUNTDOWN_MINUTES] = 60,
        [COUNTDOWN_SECONDS] = 1
    };
    const uint64_t maximum = 100 * 3600 - 1;
    uint64_t seconds = cd_seconds(countdown, now);
    uint64_t step = units[field];

    if (increase)
    {
        seconds = seconds > maximum - step ? maximum : seconds + step;
    }
    else
    {
        seconds = seconds < step ? 0 : seconds - step;
    }

    cd_reset(countdown, seconds);
}
