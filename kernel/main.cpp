extern "C" void kernel_main() {
    volatile char* vga = (volatile char*)0xB8000;
    vga[0] = 'S';
    vga[1] = 0x0F; // white on black

    while (1) {
        __asm__ volatile ("hlt");
    }
}
