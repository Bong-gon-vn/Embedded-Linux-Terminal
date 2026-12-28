#ifndef M5_MENU_H
#define M5_MENU_H

enum { MENU_COLUMNS = 3 };

typedef enum
{
    MENU_MONITOR,
    MENU_CLOCK,
    MENU_STOPWATCH,
    MENU_COUNTDOWN,
    MENU_ADMIN,
    MENU_SNAKE
} MenuItem;

int menu_count(void);
const char *menu_name(int index);
#endif
