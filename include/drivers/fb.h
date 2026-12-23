/* GPL-3.0 License Only. */
/* Copyright someVeryCoolProgrammer 2026 */

#ifndef FB_H
#define FB_H

#include <lib/types/int.h>

struct limine_framebuffer;

uint64 fb_channel(uint8 value, uint8 mask_size, uint8 mask_shift);
uint32 fb_pixel(struct limine_framebuffer *fb, uint8 red, uint8 green, uint8 blue);
void draw_pixel(struct limine_framebuffer *fb, uint32 x, uint32 y, uint8 r, uint8 g, uint8 b);

#endif
