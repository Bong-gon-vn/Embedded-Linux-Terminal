#include "app.h"
#include "input.h"
#include "key_repeat.h"

#include "../graphics/framebuffer.h"
#include "../graphics/graphics.h"
#include "../graphics/font.h"

#include "../apps/menu.h"
#include "../apps/system_monitor.h"
#include "../apps/clock_app.h"
#include "../apps/stopwatch.h"
#include "../apps/countdown.h"
#include "../apps/admin.h"
#include "../apps/snake.h"

#include <stdio.h>

static Page page = PAGE_MENU;
static int selected = 0;
static uint8_t previous = 0;

/* Keys that auto-repeat while held in the menu. */
static const uint8_t MENU_REPEAT_KEYS = KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT;
static const uint64_t MENU_REPEAT_INTERVAL_MS = 300;
static KeyRepeat menu_repeat;

static Stopwatch sw;
static Countdown cd;
static Admin admin;
static Snake snake;
static CountdownField countdown_field;
static const uint64_t COUNTDOWN_REPEAT_INTERVAL_MS = 80;
static KeyRepeat countdown_repeat;

static uint64_t tick = 0;
static int running = 1;

static const uint16_t BG = 0xFFFF;
static const uint16_t PANEL = 0xFFFF;
static const uint16_t WHITE = 0x0000;
static const uint16_t MUTED = 0x0000;
static const uint16_t ACCENT = 0x0000;
static const uint16_t GREEN = 0x0000;
static const uint16_t RED = 0xF800;

void app_init(void)
{
    page = PAGE_MENU;
    selected = 0;
    previous = 0;
    key_repeat_reset(&menu_repeat);

    sw_reset(&sw);
    cd_reset(&cd, 60);
    countdown_field = COUNTDOWN_HOURS;

    tick = 0;
    running = 1;
}

static void update_countdown(AppInput in, uint8_t pressed)
{
    uint8_t held = in.keys & (KEY_UP | KEY_DOWN);
    pressed |= key_repeat_update(&countdown_repeat, held, in.now_ms, COUNTDOWN_REPEAT_INTERVAL_MS);

    if ((pressed & KEY_LEFT) && countdown_field > COUNTDOWN_HOURS)
    {
        countdown_field--;
    }
    if ((pressed & KEY_RIGHT) && countdown_field < COUNTDOWN_SECONDS)
    {
        countdown_field++;
    }

    if (pressed & KEY_SELECT)
    {
        cd_toggle(&cd, in.now_ms);
    }

    bool up = (pressed & KEY_UP) != 0;
    bool down = (pressed & KEY_DOWN) != 0;
    if (up != down)
    {
        cd_adjust(&cd, in.now_ms, countdown_field, up);
    }
}

void app_update(AppInput in)
{
    if (in.keys & KEY_QUIT)
    {
        running = 0;
        return;
    }

    uint8_t pressed = (uint8_t)(in.keys & ~previous);

    previous = in.keys & (uint8_t)~KEY_QUIT;
    tick = in.now_ms;

    if (page == PAGE_MENU)
    {
        uint8_t held = (uint8_t)(in.keys & MENU_REPEAT_KEYS);
        pressed |= key_repeat_update(&menu_repeat, held, in.now_ms, MENU_REPEAT_INTERVAL_MS);
    }
    else
    {
        key_repeat_reset(&menu_repeat);
    }

    if (page == PAGE_MENU)
    {
        if (pressed & KEY_LEFT)
        {
            selected = (selected + menu_count() - 1) % menu_count();
        }

        if (pressed & KEY_RIGHT)
        {
            selected = (selected + 1) % menu_count();
        }

        if (pressed & KEY_UP)
        {
            if (selected >= MENU_COLUMNS)
            {
                selected -= MENU_COLUMNS;
            }
        }

        if (pressed & KEY_DOWN)
        {
            if (selected + MENU_COLUMNS < menu_count())
            {
                selected += MENU_COLUMNS;
            }
        }

        if (pressed & KEY_SELECT)
        {
            switch (selected)
            {
                case MENU_MONITOR:
                    page = PAGE_MONITOR;
                    break;

                case MENU_CLOCK:
                    page = PAGE_CLOCK;
                    break;

                case MENU_STOPWATCH:
                    page = PAGE_STOPWATCH;
                    break;

                case MENU_COUNTDOWN:
                    page = PAGE_COUNTDOWN;
                    key_repeat_reset(&countdown_repeat);
                    break;

                case MENU_ADMIN:
                    admin = (Admin){0};
                    page = PAGE_ADMIN;
                    break;

                case MENU_SNAKE:
                    snake_init(&snake);
                    page = PAGE_SNAKE;
                    break;
            }
        }
    }
    else if (page == PAGE_ADMIN)
    {
        if (!admin_update(&admin, pressed))
        {
            page = PAGE_MENU;
        }
    }
    else if (pressed & KEY_RETURN)
    {
        page = PAGE_MENU;
    }
    else if (page == PAGE_STOPWATCH)
    {
        if (pressed & KEY_SELECT)
        {
            sw_toggle(&sw, in.now_ms);
        }

        if (pressed & KEY_LEFT)
        {
            sw_reset(&sw);
        }
    }
    else if (page == PAGE_COUNTDOWN)
    {
        update_countdown(in, pressed);
    }
    else if (page == PAGE_SNAKE)
    {
        snake_update(&snake, pressed, in.now_ms);
    }
}

Page app_page(void)
{
    return page;
}

bool app_should_quit(void)
{
    return !running;
}

static void header(const char *title)
{
    fb_fill_rect(0, 0, 320, 34, 0xFFFF);
    font_text(12, 12, title, WHITE, 1);
    gfx_line(0, 34, 319, 34, ACCENT);
}

static void draw_centered_text(int y, const char *text, uint16_t color, int scale)
{
    int x = (320 - font_width(text, scale)) / 2;
    font_text(x, y, text, color, scale);
}

static void draw_home_icon(int index, int x, int y, int selected_icon)
{
    const uint16_t icon_color = selected_icon ? 0xFFFF : 0x0000;
    const uint16_t icon_bg = selected_icon ? 0x0000 : 0xFFFF;
    const uint16_t border_color = selected_icon ? 0xFFFF : 0x0000;

    /* Selection changes colors only. The icon geometry stays identical. */
    gfx_fill_round_rect(x, y, 48, 48, 10, icon_bg);
    gfx_round_rect(x, y, 48, 48, 10, border_color);

    if (index == MENU_MONITOR)
    {
        /* Monitor: outline-only screen, stand and outlined activity bars. */
        gfx_round_rect(x + 9, y + 9, 30, 25, 3, icon_color);
        gfx_line(x + 15, y + 38, x + 33, y + 38, icon_color);
        gfx_line(x + 24, y + 34, x + 24, y + 38, icon_color);
        gfx_rect(x + 14, y + 24, 5, 6, icon_color);
        gfx_rect(x + 22, y + 19, 5, 11, icon_color);
        gfx_rect(x + 30, y + 14, 5, 16, icon_color);
    }
    else if (index == MENU_CLOCK)
    {
        /* Clock: circular face and hands. */
        gfx_circle(x + 24, y + 24, 15, icon_color);
        gfx_line(x + 24, y + 24, x + 24, y + 14, icon_color);
        gfx_line(x + 24, y + 24, x + 33, y + 29, icon_color);
        gfx_fill_circle(x + 24, y + 24, 1, icon_color);
    }
    else if (index == MENU_STOPWATCH)
    {
        /* Stopwatch: top button, outer ring and hands. */
        gfx_round_rect(x + 20, y + 5, 8, 5, 2, icon_color);
        gfx_line(x + 24, y + 10, x + 24, y + 14, icon_color);
        gfx_circle(x + 24, y + 28, 13, icon_color);
        gfx_line(x + 24, y + 28, x + 24, y + 19, icon_color);
        gfx_line(x + 24, y + 28, x + 31, y + 32, icon_color);
    }
    else if (index == MENU_COUNTDOWN)
    {
        /* Countdown: timer top and clock face. */
        gfx_line(x + 18, y + 8, x + 30, y + 8, icon_color);
        gfx_line(x + 24, y + 8, x + 24, y + 13, icon_color);
        gfx_circle(x + 24, y + 28, 13, icon_color);
        gfx_line(x + 24, y + 28, x + 24, y + 19, icon_color);
        gfx_line(x + 24, y + 28, x + 32, y + 28, icon_color);
    }
    else if (index == MENU_ADMIN)
    {
        gfx_circle(x + 24, y + 15, 7, icon_color);
        gfx_round_rect(x + 10, y + 25, 28, 13, 5, icon_color);
    }
    else if (index == MENU_SNAKE)
    {
        gfx_line(x + 12, y + 34, x + 24, y + 34, icon_color);
        gfx_line(x + 24, y + 34, x + 24, y + 20, icon_color);
        gfx_line(x + 24, y + 20, x + 34, y + 20, icon_color);
        gfx_fill_rect(x + 33, y + 17, 6, 7, icon_color);
        gfx_fill_rect(x + 34, y + 9, 3, 3, icon_color);
    }
}

static void draw_home_screen(void)
{
    fb_clear(0xFFFF);

    for (int i = 0; i < menu_count(); i++)
    {
        int icon_x = 32 + (i % MENU_COLUMNS) * 104;
        int icon_y = 42 + (i / MENU_COLUMNS) * 95;
        const char *label = menu_name(i);
        int text_x = icon_x + (48 - font_width(label, 1)) / 2;

        draw_home_icon(i, icon_x, icon_y, i == selected);
        font_text(text_x, icon_y + 54, label, MUTED, 1);
    }
}

static void draw_countdown(void)
{
    uint64_t seconds = cd_seconds(&cd, tick);
    char time[32];
    snprintf(time, sizeof(time), "%02llu:%02llu:%02llu",
             (unsigned long long)(seconds / 3600),
             (unsigned long long)(seconds / 60 % 60),
             (unsigned long long)(seconds % 60));

    const int scale = 2;
    int x = (SCREEN_WIDTH - font_width(time, scale)) / 2;
    int character_width = font_width("0", scale);

    for (int i = 0; time[i] != '\0'; i++)
    {
        bool selected_digit = time[i] != ':' && i / 3 == (int)countdown_field;
        font_char(x + i * character_width, 100, time[i], selected_digit ? RED : ACCENT, scale);
    }

    draw_centered_text(150, cd.running ? "SELECT: PAUSE" : "SELECT: START", WHITE, 1);
    draw_centered_text(176, "UP/DOWN: CHANGE TIME", MUTED, 1);
    draw_centered_text(198, "LEFT/RIGHT: HOURS MIN SEC", MUTED, 1);
}

void app_render(void)
{
    fb_clear(BG);

    if (page == PAGE_MENU)
    {
        draw_home_screen();
        return;
    }
    if (page == PAGE_ADMIN)
    {
        admin_render(&admin);
        return;
    }
    if (page == PAGE_SNAKE)
    {
        header("SNAKE");
        snake_render(&snake);
        font_text(10, 224, "RETURN: BACK", MUTED, 1);
        return;
    }

    const char *title;

    if (page == PAGE_MONITOR)
    {
        title = "SYSTEM MONITOR";
    }
    else if (page == PAGE_CLOCK)
    {
        title = "CLOCK";
    }
    else if (page == PAGE_STOPWATCH)
    {
        title = "STOPWATCH";
    }
    else
    {
        title = "COUNTDOWN";
    }

    header(title);

    if (page == PAGE_MONITOR)
    {
        unsigned cpu;
        unsigned mem;
        char buffer[32];

        monitor_read(&cpu, &mem);

        font_text(14, 62, "CPU USAGE", WHITE, 1);
        gfx_rect(14, 83, 292, 18, 0x0000);
        fb_fill_rect(15, 84, (int)(290 * cpu / 100), 16, 0x0000);

        snprintf(buffer, sizeof(buffer), "%u PERCENT", cpu);
        font_text(14, 111, buffer, WHITE, 1);

        font_text(14, 145, "MEMORY USAGE", WHITE, 1);
        gfx_rect(14, 166, 292, 18, 0x0000);
        fb_fill_rect(15, 167, (int)(290 * mem / 100), 16, 0x0000);

        snprintf(buffer, sizeof(buffer), "%u PERCENT", mem);
        font_text(14, 194, buffer, WHITE, 1);
    }
    else if (page == PAGE_CLOCK)
    {
        char buffer[32];

        clock_format(buffer, sizeof(buffer));

        draw_centered_text(105, buffer, ACCENT, 2);
        draw_centered_text(150, "SYSTEM LOCAL TIME", MUTED, 1);
    }
    else if (page == PAGE_STOPWATCH)
    {
        uint64_t ms = sw_value(&sw, tick);
        char buffer[32];

        snprintf(
            buffer,
            sizeof(buffer),
            "%02llu:%02llu:%02llu",
            (unsigned long long)(ms / 3600000),
            (unsigned long long)((ms / 60000) % 60),
            (unsigned long long)((ms / 1000) % 60)
        );

        draw_centered_text(100, buffer, ACCENT, 2);

        const char *status = sw.running ? "SELECT: PAUSE" : "SELECT: START";

        draw_centered_text(155, status, WHITE, 1);
        draw_centered_text(180, "LEFT: RESET", MUTED, 1);
    }
    else if (page == PAGE_COUNTDOWN)
    {
        draw_countdown();
    }
    font_text(10, 224, "RETURN: BACK", MUTED, 1);
}
