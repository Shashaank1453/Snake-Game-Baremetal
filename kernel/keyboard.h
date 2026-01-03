#pragma once
#include <stdint.h>

/* =========================================================
   PORT I/O
   ========================================================= */

static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    asm volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

/* =========================================================
   KEYBOARD CONTROLLER
   ========================================================= */

static inline int keyboard_has_data() {
    return inb(0x64) & 1;   // Output buffer full
}

static inline uint8_t keyboard_read_scancode() {
    return inb(0x60);
}

/* =========================================================
   SCANCODE → ASCII (Set 1)
   ========================================================= */

static inline char scancode_to_char(uint8_t sc) {
    switch (sc) {
        case 0x11: return 'w';
        case 0x1E: return 'a';
        case 0x1F: return 's';
        case 0x20: return 'd';
        case 0x39: return ' ';
        default:   return 0;
    }
}

/* =========================================================
   NON-BLOCKING INPUT
   ========================================================= */

static inline char get_input() {
    if (keyboard_has_data()) {
        uint8_t sc = keyboard_read_scancode();

        // Ignore key releases
        if (!(sc & 0x80))
            return scancode_to_char(sc);
    }
    return 0; // IMPORTANT: no input
}
