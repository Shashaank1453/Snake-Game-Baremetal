#include "vga.h"
#include "keyboard.h"

/* =========================================================
   SIMPLE DELAY
   ========================================================= */

static void delay() {
    for (volatile int i = 0; i < 80000000; i++);
}

/* =========================================================
   GAME STATE
   ========================================================= */

static const int MAX_SNAKE = 128;

int snake_x[MAX_SNAKE];
int snake_y[MAX_SNAKE];
int snake_len;

int dx, dy;
int food_x, food_y;

/* =========================================================
   RENDERING
   ========================================================= */

void clear_playfield() {
    for (int y = 1; y < VGA_HEIGHT - 1; y++)
        for (int x = 1; x < VGA_WIDTH - 1; x++)
            put_char(x, y, ' ', WHITE, BLACK);
}

void draw_snake() {
    for (int i = 0; i < snake_len; i++)
        draw_block(snake_x[i], snake_y[i], LIGHT_GREEN);

    draw_block(snake_x[0], snake_y[0], RED);
}

void draw_food() {
    put_char(food_x, food_y, '*', YELLOW, BLACK);
}

/* =========================================================
   GAME LOGIC
   ========================================================= */

void spawn_food() {
    food_x = 10 + (snake_len * 7) % (VGA_WIDTH - 12);
    food_y = 5  + (snake_len * 5) % (VGA_HEIGHT - 7);
}

int check_collision(int x, int y) {
    if (x <= 0 || x >= VGA_WIDTH - 1) return 1;
    if (y <= 0 || y >= VGA_HEIGHT - 1) return 1;

    for (int i = 0; i < snake_len; i++)
        if (snake_x[i] == x && snake_y[i] == y)
            return 1;

    return 0;
}

void update_snake() {
    for (int i = snake_len - 1; i > 0; i--) {
        snake_x[i] = snake_x[i - 1];
        snake_y[i] = snake_y[i - 1];
    }

    snake_x[0] += dx;
    snake_y[0] += dy;

    if (snake_x[0] == food_x && snake_y[0] == food_y) {
        if (snake_len < MAX_SNAKE - 1)
            snake_len++;
        spawn_food();
    }
}

/* =========================================================
   SCREENS
   ========================================================= */

void show_start_screen() {
    clear_screen(WHITE, BLACK);
    draw_border();

    const char* msg = "PRESS SPACE TO START";
    for (int i = 0; msg[i]; i++)
        put_char(30 + i, 12, msg[i], YELLOW, BLACK);

    while (1) {
        if (get_input() == ' ')
            return;
    }
}

void show_game_over() {
    clear_screen(WHITE, BLACK);
    draw_border();

    const char* msg = "GAME OVER - PRESS SPACE";
    for (int i = 0; msg[i]; i++)
        put_char(28 + i, 12, msg[i], LIGHT_RED, BLACK);

    while (1) {
        if (get_input() == ' ')
            return;
    }
}

/* =========================================================
   GAME LOOP
   ========================================================= */

void game_loop() {
    snake_len = 100;
    dx = 1; dy = 0;

    for (int i = 0; i < snake_len; i++) {
        snake_x[i] = 40 - i;
        snake_y[i] = 12;
    }

    spawn_food();

    while (1) {
        char c = get_input();

        if (c == 'w' && dy == 0) { dx = 0; dy = -1; }
        if (c == 's' && dy == 0) { dx = 0; dy = 1; }
        if (c == 'a' && dx == 0) { dx = -1; dy = 0; }
        if (c == 'd' && dx == 0) { dx = 1; dy = 0; }

        int nx = snake_x[0] + dx;
        int ny = snake_y[0] + dy;

        if (check_collision(nx, ny))
            return;

        update_snake();

        clear_playfield();
        draw_food();
        draw_snake();

        delay();
    }
}

/* =========================================================
   KERNEL ENTRY
   ========================================================= */

extern "C" void kernel_main() {
    while (1) {
        show_start_screen();
        clear_screen(WHITE, BLACK);
        draw_border();
        game_loop();
        show_game_over();
    }
}
