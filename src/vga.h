#ifndef VGA_H
#define VGA_H

#include <stdint.h>

/* DTEK-V mmap */
#define VGA_DMA_BASE  0x04000100   /* VGA DMA registers: 0x4000100-0x400010f */
#define VGA_FB_FIRST  0x08000000  /* VGA buffer:        0x8000000-0x80257ff */
#define VGA_FB_LAST   0x080257ff   /* last valid byte address (inclusive)    */

#define VGA_WIDTH 320
#define VGA_HEIGHT 240

typedef uint16_t color_t;

/* Initiera VGA, peka DMAn på bufferten*/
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

#endif