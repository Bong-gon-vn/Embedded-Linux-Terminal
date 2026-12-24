#include "pi_display.h"

#include "../../graphics/framebuffer.h"

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

#define FRAME_PIXELS (SCREEN_WIDTH * SCREEN_HEIGHT)
#define FRAME_BYTES (FRAME_PIXELS * 2)

/* Last frame that reached the LCD, used to skip identical writes. */
static uint16_t shown[FRAME_PIXELS];
static int shown_valid = 0;

int pi_display_open(const char *path)
{
    shown_valid = 0;
    return open(path, O_WRONLY | O_CLOEXEC);
}

static int write_all(int fd, const uint8_t *data, size_t total)
{
    size_t offset = 0;

    while (offset < total)
    {
        ssize_t n = write(fd, data + offset, total - offset);

        if (n < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }

            return -1;
        }

        if (n == 0)
        {
            errno = EIO;
            return -1;
        }

        offset += (size_t)n;
    }

    return 0;
}

int pi_display_present(int fd, const unsigned short *pixels)
{
    static uint8_t out[FRAME_BYTES];

    if (shown_valid && memcmp(shown, pixels, sizeof(shown)) == 0)
    {
        return 0;
    }

    /* The driver expects the high byte first. */
    for (int i = 0; i < FRAME_PIXELS; i++)
    {
        out[2 * i] = (uint8_t)(pixels[i] >> 8);
        out[2 * i + 1] = (uint8_t)pixels[i];
    }

    if (write_all(fd, out, sizeof(out)) < 0)
    {
        shown_valid = 0;
        return -1;
    }

    memcpy(shown, pixels, sizeof(shown));
    shown_valid = 1;
    return 0;
}
