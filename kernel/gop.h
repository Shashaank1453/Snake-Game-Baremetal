#include <efi.h>

extern EFI_GRAPHICS_OUTPUT_PROTOCOL *gop;

void put_pixel(UINT32 x, UINT32 y, UINT32 color) {
    UINT32 *fb = (UINT32*) gop->Mode->FrameBufferBase;
    UINT32 pitch = gop->Mode->Info->PixelsPerScanLine;
    fb[y * pitch + x] = color;
}
