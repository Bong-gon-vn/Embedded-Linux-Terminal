#ifndef M5_SNAKE_H
#define M5_SNAKE_H

#include <stdint.h>

enum { SNAKE_COLUMNS = 26, SNAKE_ROWS = 15, SNAKE_CAPACITY = SNAKE_COLUMNS * SNAKE_ROWS };

typedef struct
{
    int x;
    int y;
} SnakeCell;

typedef enum
{
    SNAKE_READY,
    SNAKE_PLAYING,
    SNAKE_LOST,
    SNAKE_WON
} SnakeStatus;

typedef struct
{
    SnakeCell body[SNAKE_CAPACITY];
    int length;
    SnakeCell direction;
    SnakeCell next_direction;
    SnakeCell food;
    SnakeStatus status;
    uint64_t next_step_ms;
    uint32_t random_state;
} Snake;

void snake_init(Snake *snake);
void snake_update(Snake *snake, uint8_t pressed, uint64_t now_ms);
void snake_render(const Snake *snake);

#endif
