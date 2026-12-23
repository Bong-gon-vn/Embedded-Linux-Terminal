#include "graphics.h"
#include "framebuffer.h"

#include <stdlib.h>

void gfx_pixel(int x, int y, uint16_t color)
{
    fb_set_pixel(x, y, color);
}

void gfx_line(int x0, int y0, int x1, int y1, uint16_t color)
{
    int dx = abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;

    for (;;)
    {
        gfx_pixel(x0, y0, color);

        if (x0 == x1 && y0 == y1)
        {
            break;
        }

        int twice_error = 2 * error;

        if (twice_error >= dy)
        {
            error += dy;
            x0 += sx;
        }

        if (twice_error <= dx)
        {
            error += dx;
            y0 += sy;
        }
    }
}

void gfx_rect(int x, int y, int width, int height, uint16_t color)
{
    if (width <= 0 || height <= 0)
    {
        return;
    }

    gfx_line(x, y, x + width - 1, y, color);
    gfx_line(x, y + height - 1, x + width - 1, y + height - 1, color);
    gfx_line(x, y, x, y + height - 1, color);
    gfx_line(x + width - 1, y, x + width - 1, y + height - 1, color);
}

void gfx_fill_rect(int x, int y, int width, int height, uint16_t color)
{
    fb_fill_rect(x, y, width, height, color);
}

void gfx_circle(int cx, int cy, int radius, uint16_t color)
{
    if (radius < 0)
    {
        return;
    }

    int x = radius;
    int y = 0;
    int error = 1 - radius;

    while (x >= y)
    {
        gfx_pixel(cx + x, cy + y, color);
        gfx_pixel(cx + y, cy + x, color);
        gfx_pixel(cx - y, cy + x, color);
        gfx_pixel(cx - x, cy + y, color);
        gfx_pixel(cx - x, cy - y, color);
        gfx_pixel(cx - y, cy - x, color);
        gfx_pixel(cx + y, cy - x, color);
        gfx_pixel(cx + x, cy - y, color);

        y++;

        if (error < 0)
        {
            error += 2 * y + 1;
        }
        else
        {
            x--;
            error += 2 * (y - x) + 1;
        }
    }
}

void gfx_fill_circle(int cx, int cy, int radius, uint16_t color)
{
    if (radius < 0)
    {
        return;
    }

    for (int y = -radius; y <= radius; y++)
    {
        int x = 0;

        while ((x + 1) * (x + 1) + y * y <= radius * radius)
        {
            x++;
        }

        gfx_line(cx - x, cy + y, cx + x, cy + y, color);
    }
}

void gfx_fill_round_rect(int x, int y, int width, int height, int radius, uint16_t color)
{
    if (width <= 0 || height <= 0)
    {
        return;
    }

    if (radius < 0)
    {
        radius = 0;
    }

    if (radius > width / 2)
    {
        radius = width / 2;
    }

    if (radius > height / 2)
    {
        radius = height / 2;
    }

    for (int row = 0; row < height; row++)
    {
        int inset = 0;

        if (radius > 0 && row < radius)
        {
            int dy = radius - row;

            while (inset < radius &&
                   (radius - inset) * (radius - inset) + dy * dy >
                       radius * radius)
            {
                inset++;
            }
        }
        else if (radius > 0 && row >= height - radius)
        {
            int dy = row - (height - radius - 1);

            while (inset < radius &&
                   (radius - inset) * (radius - inset) + dy * dy >
                       radius * radius)
            {
                inset++;
            }
        }

        int line_width = width - inset * 2;

        if (line_width > 0)
        {
            fb_fill_rect(x + inset, y + row, line_width, 1, color);
        }
    }
}

void gfx_round_rect(int x, int y, int width, int height, int radius, uint16_t color)
{
    if (width <= 0 || height <= 0)
    {
        return;
    }

    if (radius < 0)
    {
        radius = 0;
    }

    if (radius > width / 2)
    {
        radius = width / 2;
    }

    if (radius > height / 2)
    {
        radius = height / 2;
    }

    if (radius == 0)
    {
        gfx_rect(x, y, width, height, color);
        return;
    }

    gfx_line(x + radius, y, x + width - radius - 1, y, color);
    gfx_line(x + radius, y + height - 1, x + width - radius - 1, y + height - 1, color);
    gfx_line(x, y + radius, x, y + height - radius - 1, color);
    gfx_line(x + width - 1, y + radius, x + width - 1, y + height - radius - 1, color);

    for (int dy = 0; dy <= radius; dy++)
    {
        int dx = 0;

        while ((dx + 1) * (dx + 1) + dy * dy <= radius * radius)
        {
            dx++;
        }

        int left_center = x + radius;
        int right_center = x + width - radius - 1;
        int top_center = y + radius;
        int bottom_center = y + height - radius - 1;

        gfx_pixel(left_center - dx, top_center - dy, color);
        gfx_pixel(left_center - dy, top_center - dx, color);
        gfx_pixel(right_center + dx, top_center - dy, color);
        gfx_pixel(right_center + dy, top_center - dx, color);
        gfx_pixel(left_center - dx, bottom_center + dy, color);
        gfx_pixel(left_center - dy, bottom_center + dx, color);
        gfx_pixel(right_center + dx, bottom_center + dy, color);
        gfx_pixel(right_center + dy, bottom_center + dx, color);
    }
}
