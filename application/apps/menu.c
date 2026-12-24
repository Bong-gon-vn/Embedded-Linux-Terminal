#include "menu.h"

static const char *const items[] = {
    [MENU_MONITOR] = "MONITOR",
    [MENU_CLOCK] = "CLOCK",
    [MENU_STOPWATCH] = "STOPWATCH",
    [MENU_COUNTDOWN] = "COUNTDOWN",
    [MENU_ADMIN] = "ADMIN",
    [MENU_SNAKE] = "SNAKE"
};

int menu_count(void)
{
    return sizeof(items) / sizeof(items[0]);
}

const char *menu_name(int index)
{
    return index >= 0 && index < menu_count() ? items[index] : "";
}
