#pragma once
#include <stdint.h>

/* =========================================================
   VGA TEXT MODE CONSTANTS
   ========================================================= */

static const int VGA_WIDTH  = 80;
static const int VGA_HEIGHT = 25;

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
   VGA LOW-LEVEL HELPERS
   ========================================================= */

static inline uint16_t vga_entry(char c, uint8_t fg, uint8_t bg) {
    return (uint16_t)c | ((uint16_t)(fg | (bg << 4)) << 8);
}

static inline void clear_screen(uint8_t fg, uint8_t bg) {
    uint16_t blank = vga_entry(' ', fg, bg);
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA[i] = blank;
    }
}

static inline void put_char(int x, int y, char c, uint8_t fg, uint8_t bg) {
    if (x < 0 || x >= VGA_WIDTH)  return;
    if (y < 0 || y >= VGA_HEIGHT) return;
    VGA[y * VGA_WIDTH + x] = vga_entry(c, fg, bg);
}

/* =========================================================
   BASIC DRAWING
   ========================================================= */

static inline void draw_border() {
    for (int x = 0; x < VGA_WIDTH; x++) {
        put_char(x, 0, '-', WHITE, BLACK);
        put_char(x, VGA_HEIGHT - 1, '-', WHITE, BLACK);
    }
    for (int y = 0; y < VGA_HEIGHT; y++) {
        put_char(0, y, '|', WHITE, BLACK);
        put_char(VGA_WIDTH - 1, y, '|', WHITE, BLACK);
    }
}

static inline void draw_block(int x, int y, uint8_t color) {
    put_char(x, y, (char)219, color, BLACK); // █
}

/* ====================================================*/
