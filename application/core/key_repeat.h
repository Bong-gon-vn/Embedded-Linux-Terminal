#ifndef M5_KEY_REPEAT_H
#define M5_KEY_REPEAT_H

#include <stdint.h>

#define KEY_REPEAT_DELAY_MS 1000u

typedef struct
{
    uint8_t held;     /* Keys being held on the previous update. */
    uint64_t next_ms; /* Time of the next repeat. */
} KeyRepeat;

void key_repeat_reset(KeyRepeat *repeat);

/*
 * Call once per loop with the keys currently held and the repeat interval.
 * Returns the keys that should count as pressed again, or 0.
 */
uint8_t key_repeat_update(KeyRepeat *repeat, uint8_t held, uint64_t now_ms, uint64_t interval_ms);

#endif
