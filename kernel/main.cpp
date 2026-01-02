// kernel/main.cpp
// VGA text-mode renderer with a static, hardcoded Snake

#include <stdint.h>

/* =========================================================
   VGA TEXT MODE CONSTANTS
   ========================================================= */

static const int VGA_WIDTH  = 80;
static const int VGA_HEIGHT = 25;

// VGA memory starts here
static volatile uint16_t* const VGA = (uint16_t*)0xB8000;

/* =========================================================
   COLOR DEFINITIONS
   ========================================================= */

enum Color {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    BROWN = 6,
    LIGHT_GREY = 7,
    DARK_GREY = 8,
    LIGHT_BLUE = 9,
    LIGHT_GREEN = 10,
    LIGHT_CYAN = 11,
    LIGHT_RED = 12,
    LIGHT_MAGENTA = 13,
    YELLOW = 14,
    WHITE = 15
};

/* =========================================================
   LOW-LEVEL VGA HELPERS
   ========================================================= */

// Combine character + color into VGA entry
static inline uint16_t vga_entry(char c, uint8_t fg, uint8_t bg) {
    return (uint16_t)c | ((uint16_t)(fg | (bg << 4)) << 8);
}

// Clear entire screen
void clear_screen(uint8_t fg, uint8_t bg) {
    uint16_t blank = vga_entry(' ', fg, bg);
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA[i] = blank;
    }
}

// Draw a single character at (x, y)
void put_char(int x, int y, char c, uint8_t fg, uint8_t bg) {
    if (x < 0 || x >= VGA_WIDTH)  return;
    if (y < 0 || y >= VGA_HEIGHT) return;
    VGA[y * VGA_WIDTH + x] = vga_entry(c, fg, bg);
}

/* =========================================================
   BASIC SHAPES
   ========================================================= */

// Draw screen border
void draw_border() {
    for (int x = 0; x < VGA_WIDTH; x++) {
        put_char(x, 0, '-', WHITE, BLACK);
        put_char(x, VGA_HEIGHT - 1, '-', WHITE, BLACK);
    }

    for (int y = 0; y < VGA_HEIGHT; y++) {
        put_char(0, y, '|', WHITE, BLACK);
        put_char(VGA_WIDTH - 1, y, '|', WHITE, BLACK);
    }
}

// Draw a single snake block
void draw_block(int x, int y, uint8_t color) {
    put_char(x, y, (char)219, color, BLACK); // █
}

/* =========================================================
   STATIC SNAKE (NO LOGIC)
   ========================================================= */

void draw_static_snake() {
    // Hardcoded snake coordinates
    const int length = 6;

    int snake_x[length] = {40, 39, 38, 37, 36, 35};
    int snake_y[length] = {12, 12, 12, 12, 12, 12};

    for (int i = 0; i < length; i++) {
        draw_block(snake_x[i], snake_y[i], LIGHT_GREEN);
    }
}

/* =========================================================
   KERNEL ENTRY POINT
   ========================================================= */

extern "C" void kernel_main() {

    // Clear screen
    clear_screen(WHITE, BLACK);

    // Draw static UI
    draw_border();
    draw_static_snake();

    // Halt forever
    while (1) {
        __asm__ volatile ("hlt");
    }
}
