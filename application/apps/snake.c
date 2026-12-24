#include "snake.h"

#include "../core/input.h"
#include "../graphics/font.h"
#include "../graphics/framebuffer.h"
#include "../graphics/graphics.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

enum { START_LENGTH = 3, STEP_MS = 180, CELL_SIZE = 10, BOARD_Y = 50 };

static bool same_cell(SnakeCell first, SnakeCell second)
{
    return first.x == second.x && first.y == second.y;
}

static bool occupies(const Snake *snake, SnakeCell cell, int length)
{
    for (int i = 0; i < length; i++)
    {
        if (same_cell(snake->body[i], cell))
        {
            return true;
        }
    }
    return false;
}

void snake_init(Snake *snake)
{
    snake->length = START_LENGTH;
    snake->status = SNAKE_READY;
    snake->direction = (SnakeCell){1, 0};
    snake->next_direction = snake->direction;
    for (int i = 0; i < START_LENGTH; i++)
    {
        snake->body[i] = (SnakeCell){SNAKE_COLUMNS / 2 - i, SNAKE_ROWS / 2};
    }
    snake->food = (SnakeCell){SNAKE_COLUMNS / 2 + 4, SNAKE_ROWS / 2};
}

static void place_food(Snake *snake)
{
    snake->random_state = snake->random_state * 1664525u + 1013904223u;
    int free_index = (int)((snake->random_state >> 8) % (SNAKE_CAPACITY - snake->length));
    for (int i = 0; i < SNAKE_CAPACITY; i++)
    {
        SnakeCell cell = {i % SNAKE_COLUMNS, i / SNAKE_COLUMNS};
        if (!occupies(snake, cell, snake->length) && free_index-- == 0)
        {
            snake->food = cell;
            break;
        }
    }
}

static SnakeCell requested_direction(uint8_t pressed, SnakeCell current)
{
    if (pressed & KEY_UP) return (SnakeCell){0, -1};
    if (pressed & KEY_DOWN) return (SnakeCell){0, 1};
    if (pressed & KEY_LEFT) return (SnakeCell){-1, 0};
    if (pressed & KEY_RIGHT) return (SnakeCell){1, 0};
    return current;
}

void snake_update(Snake *snake, uint8_t pressed, uint64_t now_ms)
{
    if (snake->status != SNAKE_PLAYING)
    {
        if (pressed & KEY_SELECT)
        {
            snake_init(snake);
            snake->status = SNAKE_PLAYING;
            snake->next_step_ms = now_ms + STEP_MS;
            snake->random_state = (uint32_t)now_ms;
        }
        return;
    }

    SnakeCell turn = requested_direction(pressed, snake->next_direction);
    if (turn.x != -snake->direction.x || turn.y != -snake->direction.y)
    {
        snake->next_direction = turn;
    }
    if (now_ms < snake->next_step_ms)
    {
        return;
    }

    snake->next_step_ms = now_ms + STEP_MS;
    snake->direction = snake->next_direction;
    SnakeCell next = {snake->body[0].x + snake->direction.x,
                      snake->body[0].y + snake->direction.y};
    bool eating = same_cell(next, snake->food);
    int moved_segments = snake->length - !eating;
    /* The last cell becomes free on this step unless the snake grows. */
    if (next.x < 0 || next.x >= SNAKE_COLUMNS || next.y < 0 || next.y >= SNAKE_ROWS ||
        occupies(snake, next, moved_segments))
    {
        snake->status = SNAKE_LOST;
        return;
    }

    memmove(snake->body + 1, snake->body, (size_t)moved_segments * sizeof(*snake->body));
    snake->body[0] = next;
    if (eating)
    {
        snake->length++;
        if (snake->length == SNAKE_CAPACITY)
        {
            snake->status = SNAKE_WON;
        }
        else
        {
            place_food(snake);
        }
    }
}

void snake_render(const Snake *snake)
{
    const uint16_t black = 0x0000;
    const uint16_t green = 0x0320;
    const uint16_t red = 0xF800;
    const int board_width = SNAKE_COLUMNS * CELL_SIZE;
    const int board_x = (SCREEN_WIDTH - board_width) / 2;
    char score[20];
    snprintf(score, sizeof(score), "SCORE: %d", snake->length - START_LENGTH);
    font_text(SCREEN_WIDTH - 12 - font_width(score, 1), 12, score, black, 1);
    gfx_rect(board_x - 1, BOARD_Y - 1, board_width + 2, SNAKE_ROWS * CELL_SIZE + 2, black);

    if (snake->status != SNAKE_WON)
    {
        fb_fill_rect(board_x + snake->food.x * CELL_SIZE + 2,
                     BOARD_Y + snake->food.y * CELL_SIZE + 2, 6, 6, red);
    }
    for (int i = 0; i < snake->length; i++)
    {
        fb_fill_rect(board_x + snake->body[i].x * CELL_SIZE + 1,
                     BOARD_Y + snake->body[i].y * CELL_SIZE + 1, 8, 8, i == 0 ? black : green);
    }

    const char *message = "ARROWS: MOVE";
    if (snake->status == SNAKE_READY) message = "SELECT: START";
    if (snake->status == SNAKE_LOST) message = "GAME OVER - SELECT: RETRY";
    if (snake->status == SNAKE_WON) message = "YOU WIN - SELECT: RETRY";
    font_text((SCREEN_WIDTH - font_width(message, 1)) / 2, 210, message, black, 1);
}
