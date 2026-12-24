#include "admin.h"

#include "../core/input.h"
#include "../graphics/font.h"
#include "../graphics/framebuffer.h"
#include "../graphics/graphics.h"

#include <stdio.h>

enum { GLYPH_WIDTH = 9, GLYPH_HEIGHT = 20, ADMIN_COLUMNS = 32, CONTRIBUTION_LINES = 8 };

static const struct
{
    const char *id;
    const char *name;
    const char *contributions[CONTRIBUTION_LINES];
} members[] = {
#include "admin_members.inc"
};

static const struct
{
    uint16_t codepoint;
    uint16_t rows[GLYPH_HEIGHT];
} glyphs[] = {
#include "admin_font.inc"
};

static const uint16_t *glyph_rows(uint32_t codepoint)
{
    size_t low = 0;
    size_t count = sizeof(glyphs) / sizeof(glyphs[0]);
    size_t high = count;
    while (low < high)
    {
        size_t mid = low + (high - low) / 2;
        if (glyphs[mid].codepoint < codepoint)
        {
            low = mid + 1;
        }
        else
        {
            high = mid;
        }
    }
    if (low < count && glyphs[low].codepoint == codepoint)
    {
        return glyphs[low].rows;
    }
    /* The table starts with printable ASCII, from space through tilde. */
    return glyphs['?' - ' '].rows;
}

static uint32_t next_codepoint(const unsigned char **text)
{
    const unsigned char *utf8 = *text;
    uint32_t codepoint = *utf8++;
    if (codepoint >= 0xC2 && codepoint <= 0xF4)
    {
        int count = codepoint < 0xE0 ? 1 : codepoint < 0xF0 ? 2 : 3;
        codepoint &= 0x7F >> (count + 1);
        while (count > 0 && (*utf8 & 0xC0) == 0x80)
        {
            codepoint = (codepoint << 6) | (*utf8++ & 0x3F);
            count--;
        }
        if (count)
        {
            codepoint = '?';
        }
    }
    *text = utf8;
    return codepoint;
}

static void draw_text(int x, int y, const char *text, uint16_t color)
{
    const unsigned char *utf8 = (const unsigned char *)text;
    for (int column = 0; column < ADMIN_COLUMNS && *utf8; column++)
    {
        const uint16_t *rows = glyph_rows(next_codepoint(&utf8));
        for (int row = 0; row < GLYPH_HEIGHT; row++)
        {
            uint16_t pixels = rows[row];
            for (int col = 0; pixels; col++, pixels >>= 1)
            {
                if (pixels & 1)
                {
                    fb_set_pixel(x + column * GLYPH_WIDTH + col, y + row, color);
                }
            }
        }
    }
}

bool admin_update(Admin *admin, uint8_t pressed)
{
    if (pressed & KEY_RETURN)
    {
        if (!admin->showing_details)
        {
            return false;
        }
        admin->showing_details = false;
        return true;
    }
    if (admin->showing_details)
    {
        return true;
    }

    if ((pressed & KEY_UP) && admin->selected > 0)
    {
        admin->selected--;
    }
    if ((pressed & KEY_DOWN) && admin->selected + 1 < sizeof(members) / sizeof(members[0]))
    {
        admin->selected++;
    }
    if (pressed & KEY_SELECT)
    {
        admin->showing_details = true;
    }
    return true;
}

static void draw_member(int x, int y, size_t index, uint16_t color)
{
    char label[ADMIN_COLUMNS * 4 + 1];
    snprintf(label, sizeof(label), "%s - %s", members[index].id, members[index].name);
    draw_text(x, y, label, color);
}

void admin_render(const Admin *admin)
{
    const uint16_t black = 0x0000;
    const uint16_t white = 0xFFFF;

    gfx_line(0, 34, SCREEN_WIDTH - 1, 34, black);
    font_text(10, 224, "RETURN: BACK", black, 1);

    if (admin->showing_details)
    {
        draw_member(12, 5, admin->selected, black);
        draw_text(14, 39, "Đóng góp", black);
        for (int row = 0; row < CONTRIBUTION_LINES; row++)
        {
            const char *line = members[admin->selected].contributions[row];
            if (line)
            {
                draw_text(14, 60 + row * GLYPH_HEIGHT, line, black);
            }
        }
        return;
    }

    font_text(12, 12, "ADMIN", black, 1);
    for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
    {
        int y = 43 + (int)i * 34;
        bool selected = i == admin->selected;
        gfx_fill_round_rect(12, y, SCREEN_WIDTH - 24, 28, 5, selected ? black : white);
        gfx_round_rect(12, y, SCREEN_WIDTH - 24, 28, 5, black);
        draw_member(18, y + 3, i, selected ? white : black);
    }
}
