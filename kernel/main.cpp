#include "vga.h"
#include "keyboard.h"

extern "C" void kernel_main() {

    clear_screen(WHITE, BLACK);
    draw_border();

    // Static snake
    int snake_x[] = {40, 39, 38, 37, 36, 35};
    int snake_y[] = {12, 12, 12, 12, 12, 12};

    for (int i = 0; i < 6; i++)
        draw_block(snake_x[i], snake_y[i], LIGHT_GREEN);
}
