#include "app.h"
#include "input.h"

#include "../graphics/framebuffer.h"
#include "../graphics/graphics.h"
#include "../graphics/font.h"

#include "../apps/menu.h"
#include "../apps/system_monitor.h"
#include "../apps/clock_app.h"
#include "../apps/stopwatch.h"
#include "../apps/countdown.h"

#include <stdio.h>

static Page page = PAGE_MENU;
static int selected = 0;
static uint8_t previous = 0;

static Stopwatch sw;
static Countdown cd;

static uint64_t tick = 0;
static int running = 1;

static const uint16_t BG = 0xFFFF;
static const uint16_t PANEL = 0xFFFF;
static const uint16_t WHITE = 0x0000;
static const uint16_t MUTED = 0x0000;
static const uint16_t ACCENT = 0x0000;
static const uint16_t GREEN = 0x0000;
static const uint16_t RED = 0x0000;

void app_init(void)
{
    page = PAGE_MENU;
    selected = 0;
    previous = 0;

    sw_reset(&sw);
    cd_reset(&cd, 60);

    tick = 0;
    running = 1;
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
            if (selected >= 3)
            {
                selected -= 3;
            }
        }

        if (pressed & KEY_DOWN)
        {
            if (selected + 3 < menu_count())
            {
                selected += 3;
            }
        }

        if (pressed & KEY_SELECT)
        {
            switch (selected)
            {
                case 0:
                    page = PAGE_MONITOR;
                    break;

                case 1:
                    page = PAGE_CLOCK;
                    break;

                case 2:
                    page = PAGE_STOPWATCH;
                    break;

                case 3:
                    page = PAGE_COUNTDOWN;
                    break;

                case 4:
                    page = PAGE_HARDWARE;
                    break;

                default:
                    running = 0;
                    break;
            }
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
        if (pressed & KEY_SELECT)
        {
            cd_toggle(&cd, in.now_ms);
        }

        if (pressed & KEY_LEFT)
        {
            cd_reset(&cd, 0);
        }

        if (pressed & KEY_UP)
        {
            uint64_t current = cd_value(&cd, in.now_ms);
            cd_reset(&cd, current / 1000 + 300);
        }

        if (pressed & KEY_DOWN)
        {
            uint64_t current = cd_value(&cd, in.now_ms);
            uint64_t seconds = current / 1000;

            if (seconds > 10)
            {
                cd_reset(&cd, seconds - 10);
            }
            else
            {
                cd_reset(&cd, 0);
            }
        }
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

    if (index == 0)
    {
        /* Monitor: outline-only screen, stand and outlined activity bars. */
        gfx_round_rect(x + 9, y + 9, 30, 25, 3, icon_color);
        gfx_line(x + 15, y + 38, x + 33, y + 38, icon_color);
        gfx_line(x + 24, y + 34, x + 24, y + 38, icon_color);
        gfx_rect(x + 14, y + 24, 5, 6, icon_color);
        gfx_rect(x + 22, y + 19, 5, 11, icon_color);
        gfx_rect(x + 30, y + 14, 5, 16, icon_color);
    }
    else if (index == 1)
    {
        /* Clock: circular face and hands. */
        gfx_circle(x + 24, y + 24, 15, icon_color);
        gfx_line(x + 24, y + 24, x + 24, y + 14, icon_color);
        gfx_line(x + 24, y + 24, x + 33, y + 29, icon_color);
        gfx_fill_circle(x + 24, y + 24, 1, icon_color);
    }
    else if (index == 2)
    {
        /* Stopwatch: top button, outer ring and hands. */
        gfx_round_rect(x + 20, y + 5, 8, 5, 2, icon_color);
        gfx_line(x + 24, y + 10, x + 24, y + 14, icon_color);
        gfx_circle(x + 24, y + 28, 13, icon_color);
        gfx_line(x + 24, y + 28, x + 24, y + 19, icon_color);
        gfx_line(x + 24, y + 28, x + 31, y + 32, icon_color);
    }
    else if (index == 3)
    {
        /* Countdown: timer top and clock face. */
        gfx_line(x + 18, y + 8, x + 30, y + 8, icon_color);
        gfx_line(x + 24, y + 8, x + 24, y + 13, icon_color);
        gfx_circle(x + 24, y + 28, 13, icon_color);
        gfx_line(x + 24, y + 28, x + 24, y + 19, icon_color);
        gfx_line(x + 24, y + 28, x + 32, y + 28, icon_color);
    }
    else
    {
        /* Hardware test: six outlined keys, not filled blocks. */
        gfx_round_rect(x + 8, y + 8, 32, 32, 4, icon_color);

        for (int button = 0; button < 6; button++)
        {
            int button_x = x + 11 + (button % 3) * 10;
            int button_y = y + 13 + (button / 3) * 13;

            gfx_round_rect(button_x, button_y, 7, 7, 2, icon_color);
        }
    }
}

static void draw_home_screen(void)
{
    static const char *labels[] = {
        "MONITOR",
        "CLOCK",
        "STOPWATCH",
        "COUNTDOWN",
        "HARDWARE"
    };

    /* Three icons on the first row, two centered on the second row. */
    static const int icon_x[] = { 32, 136, 240, 84, 188 };
    static const int icon_y[] = { 42, 42, 42, 137, 137 };

    fb_clear(0xFFFF);

    for (int i = 0; i < menu_count(); i++)
    {
        int text_width = font_width(labels[i], 1);
        int text_x = icon_x[i] + (48 - text_width) / 2;

        draw_home_icon(i, icon_x[i], icon_y[i], i == selected);
        uint16_t label_color = (i == selected) ? 0x0000 : 0x0000;
        font_text(text_x, icon_y[i] + 54, labels[i], label_color, 1);
    }
}

void app_render(void)
{
    fb_clear(BG);

    if (page == PAGE_MENU)
    {
        draw_home_screen();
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
    else if (page == PAGE_COUNTDOWN)
    {
        title = "COUNTDOWN";
    }
    else
    {
        title = "HARDWARE TEST";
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
        uint64_t ms = cd_value(&cd, tick);
        char buffer[32];

        snprintf(
            buffer,
            sizeof(buffer),
            "%02llu:%02llu",
            (unsigned long long)(ms / 60000),
            (unsigned long long)((ms / 1000) % 60)
        );

        draw_centered_text(100, buffer, ms ? ACCENT : RED, 2);

        const char *status = cd.running ? "SELECT: PAUSE" : "SELECT: START";

        draw_centered_text(150, status, WHITE, 1);
        draw_centered_text(176, "UP: 5 MIN  DOWN: 10 SEC", MUTED, 1);
        draw_centered_text(198, "LEFT: RESET 00:00", MUTED, 1);
    }
    else
    {
        const char *names[] = {
            "UP",
            "DOWN",
            "LEFT",
            "RIGHT",
            "SELECT",
            "RETURN"
        };

        font_text(14, 55, "BUTTON INPUT STATUS", WHITE, 1);

        for (int i = 0; i < 6; i++)
        {
            int x = 14 + (i % 2) * 150;
            int y = 85 + (i / 2) * 42;
            int on = (previous & (1u << i)) != 0;

            if (on)
            {
                fb_fill_rect(x, y, 132, 30, 0x0000);
                font_text(x + 10, y + 11, names[i], 0xFFFF, 1);
            }
            else
            {
                gfx_rect(x, y, 132, 30, 0x0000);
                font_text(x + 10, y + 11, names[i], 0x0000, 1);
            }
        }

    }

    if (page != PAGE_MENU)
    {
        font_text(10, 224, "RETURN: BACK", MUTED, 1);
    }
}
