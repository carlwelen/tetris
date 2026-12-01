#include <stdint.h>
#include "vga.h"

void vga_init(void)
{
    volatile uint32_t *vga_backbuffer = (volatile uint32_t *)(uintptr_t)VGA_DMA_BASE + 1;
    volatile uint32_t *vga_buffer = (volatile uint32_t *)(uintptr_t)VGA_DMA_BASE;

    *vga_backbuffer = VGA_FB_FIRST;
    *vga_buffer = 0;

    volatile uint32_t *status =
        (volatile uint32_t *)(uintptr_t)VGA_DMA_BASE + 3;
    
    while ((*status & 0x1) != 0) { /* väntar tills buffer ändring avslutas innan nästa kan skrivas till */}
}

/* Skriv en pixel till buffer*/
void vga_put_pixel(int x, int y, color_t c)
{
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) {
        return; // Error out of bounds (too beeg)
    }

    int change = (y * VGA_WIDTH + x);
    volatile color_t *buffer = (volatile color_t *)(uintptr_t)VGA_FB_FIRST;
    buffer[change] = c;
    
}

void vga_fill_rect(int x, int y, int width, int height, color_t c)
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            vga_put_pixel(x + j, y + i, c);
        }
    }
}

void vga_draw_square_cell(int x, int y, color_t c)
{
    vga_fill_rect((x+20) * 10, (y+20) * 10, 10, 10, c);
}