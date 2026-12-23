#include "menu.h"

static const char *items[] = {
    "SYSTEM MONITOR",
    "CLOCK",
    "STOPWATCH",
    "COUNTDOWN",
    "HARDWARE TEST"
};

int menu_count(void)
{
    return 5;
}

const char *menu_name(int index)
{
    return index >= 0 && index < 5 ? items[index] : "";
}
