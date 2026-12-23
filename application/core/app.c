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

static const uint16_t BG = 0x0841;
static const uint16_t PANEL = 0x10A2;
static const uint16_t WHITE = 0xFFFF;
static const uint16_t MUTED = 0x9CF3;
static const uint16_t ACCENT = 0x07FF;
static const uint16_t GREEN = 0x07E0;
static const uint16_t RED = 0xF800;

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
        if (pressed & KEY_UP)
        {
            selected = (selected + menu_count() - 1) % menu_count();
        }

        if (pressed & KEY_DOWN)
        {
            selected = (selected + 1) % menu_count();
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
    fb_fill_rect(0, 0, 320, 34, 0x18E3);
    font_text(12, 12, title, WHITE, 1);
    gfx_line(0, 34, 319, 34, ACCENT);
}

static void draw_centered_text(int y, const char *text, uint16_t color, int scale)
{
    int x = (320 - font_width(text, scale)) / 2;
    font_text(x, y, text, color, scale);
}

void app_render(void)
{
    fb_clear(BG);

    const char *title;

    if (page == PAGE_MENU)
    {
        title = "M5 USER APPLICATION";
    }
    else if (page == PAGE_MONITOR)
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

    if (page == PAGE_MENU)
    {
        font_text(12, 47, "SELECT AN APPLICATION", MUTED, 1);

        for (int i = 0; i < menu_count(); i++)
        {
            int y = 72 + i * 25;

            fb_fill_rect(
                8,
                y - 5,
                304,
                21,
                i == selected ? 0x2210 : PANEL
            );

            font_text(
                16,
                y,
                i == selected ? ">" : " ",
                i == selected ? ACCENT : MUTED,
                1
            );

            font_text(
                30,
                y,
                menu_name(i),
                i == selected ? WHITE : MUTED,
                1
            );
        }

        font_text(10, 222, "UP DOWN: MOVE  SELECT: OPEN", MUTED, 1);
    }
    else if (page == PAGE_MONITOR)
    {
        unsigned cpu;
        unsigned mem;
        char buffer[32];

        monitor_read(&cpu, &mem);

        font_text(14, 62, "CPU USAGE", WHITE, 1);
        fb_fill_rect(14, 83, 292, 18, PANEL);
        fb_fill_rect(14, 83, (int)(292 * cpu / 100), 18, ACCENT);

        snprintf(buffer, sizeof(buffer), "%u PERCENT", cpu);
        font_text(14, 111, buffer, WHITE, 1);

        font_text(14, 145, "MEMORY USAGE", WHITE, 1);
        fb_fill_rect(14, 166, 292, 18, PANEL);
        fb_fill_rect(14, 166, (int)(292 * mem / 100), 18, GREEN);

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
        draw_centered_text(198, "LEFT: RESET TO 00:00", MUTED, 1);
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

            fb_fill_rect(x, y, 132, 30, on ? 0x0460 : PANEL);
            font_text(x + 10, y + 11, names[i], on ? WHITE : MUTED, 1);
        }

    }

    if (page != PAGE_MENU)
    {
        font_text(10, 224, "RETURN: BACK", MUTED, 1);
    }
}
