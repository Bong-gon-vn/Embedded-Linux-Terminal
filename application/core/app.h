#ifndef M5_APP_H
#define M5_APP_H
#include <stdint.h>
#include <stdbool.h>
typedef enum { PAGE_MENU, PAGE_MONITOR, PAGE_CLOCK, PAGE_STOPWATCH, PAGE_COUNTDOWN, PAGE_ADMIN, PAGE_SNAKE } Page;
typedef struct { uint8_t keys; uint64_t now_ms; } AppInput;
void app_init(void);
void app_update(AppInput in);
Page app_page(void);
void app_render(void);
bool app_should_quit(void);
#endif
