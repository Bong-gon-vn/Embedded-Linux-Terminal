#include "key_repeat.h"

void key_repeat_reset(KeyRepeat *repeat)
{
    repeat->held = 0;
    repeat->next_ms = 0;
}

uint8_t key_repeat_update(KeyRepeat *repeat, uint8_t held, uint64_t now_ms, uint64_t interval_ms)
{
    /* Nothing held, or the combination changed: wait the full delay again. */
    if (held == 0 || held != repeat->held)
    {
        repeat->held = held;
        repeat->next_ms = now_ms + KEY_REPEAT_DELAY_MS;
        return 0;
    }

    if (now_ms < repeat->next_ms)
    {
        return 0;
    }

    repeat->next_ms += interval_ms;

    /* After a long stall, do not fire a burst of missed repeats. */
    if (repeat->next_ms <= now_ms)
    {
        repeat->next_ms = now_ms + interval_ms;
    }

    return held;
}
