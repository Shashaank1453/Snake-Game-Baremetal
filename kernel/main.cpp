// #include <vector>
#include "vga.h"
#include "keyboard.h"

void delay() {
    for(int i = 0; i< 1e7; i++);
}

void render_snake(int snake_x[],int snake_y[],int snake_size) {

    for (int y = 1; y < VGA_HEIGHT-1; y++) {
        for (int x = 1; x < VGA_WIDTH-1; x++) {
            put_char(x,y,' ', WHITE, BLACK);
        }
    }
    for (int i = 0; i < snake_size; i++){
        draw_block(snake_x[i], snake_y[i], LIGHT_GREEN);
    }
    draw_block(snake_x[0],snake_y[0],RED);
}

void set_home_screen() {

}

void detect_a_key() {
    
}

void update_snake_coordinates(int snake_x[], int snake_y[],int snake_size, int del_x,int del_y) {
    for(int i=snake_size-1; i>0; i--) {

        snake_x[i] = snake_x[i-1];
        snake_y[i] = snake_y[i-1];
    }
    snake_x[0] = (snake_x[1] + del_x) % (VGA_WIDTH-1);
    snake_y[0] = (snake_y[1] + del_y) % (VGA_HEIGHT-1);
    snake_x[0] = snake_x[0]==0 ? 1 : snake_x[0];
    snake_y[0] = snake_y[0]==0 ? 1 : snake_y[0];
}

void game_main_loop() {
    int del_x = 1;
    int del_y = 0;
    int snake_x[] = {40, 39, 38, 37, 36, 35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13};
    int snake_y[] = {12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,12,12};
    int snake_size = 28;
    while (1) {
        render_snake(snake_x, snake_y, snake_size);
        
        char input = get_input();
        switch ( input ) {
            case 'w':
            del_x=0;
            del_y=-1;
            break;
            case 'a':
            del_x=-1;
            del_y=0;
            break;
            case 's':
            del_x=0;
            del_y=1;
            break;
            case 'd':
            del_x=1;
            del_y=0;
            break;
        }
        
        update_snake_coordinates(snake_x,snake_y,snake_size,del_x,del_y);
        
        // crude delay
        for (volatile int i = 0; i < 1e7; i++);
    }
}



extern "C" void kernel_main() {

    clear_screen(WHITE, BLACK);
    draw_border();

    // a home screen to welcome to the game
    set_home_screen();

    // press a key to continue
    detect_a_key();

    game_main_loop();
}
