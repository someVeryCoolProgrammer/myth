/* GPL-3.0 License Only. */
/* Copyright someVeryCoolProgrammer 2026 */

#include <stddef.h>

#include <bootloader/limine.h>
#include <drivers/fb.h>
#include <lib/types/int.h>

uint64
fb_channel(uint8 value, uint8 mask_size, uint8 mask_shift)
{
	/* Scale 8-bit colours into the framebuffer given by limine
	 * and move it into the pixel. */

	uint64_t max = ((uint64)1 << mask_size) - 1;
	return (uint32)((value * max / 255) << mask_shift);
}

uint32
fb_pixel(struct limine_framebuffer *fb, uint8 red, uint8 green, uint8 blue)
{
	// Build an 8-bit pixel.

	return fb_channel(red, fb->red_mask_size, fb->red_mask_shift) |
	       fb_channel(green, fb->green_mask_size, fb->green_mask_shift) |
	       fb_channel(blue, fb->blue_mask_size, fb->blue_mask_shift);
}

void
draw_pixel(struct limine_framebuffer *fb, uint32 x, uint32 y, uint8 r, uint8 g,
	   uint8 b)
{
	volatile uint32 *Pfb = fb->address;

	Pfb[y * (fb->pitch / 4) + x] = fb_pixel(fb, r, b, g);
}
