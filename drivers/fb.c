/* GPL-3.0 License Only. */
/* Copyright someVeryCoolProgrammer 2026 */

#include <stddef.h>

#include <bootloader/limine.h>
#include <drivers/fb.h>

uint64 
fb_channel(uint8 value, uint8 mask_size, uint8 mask_shift)
{
	/* Scale 8-bit colours into the framebuffer given by limine
	 * and move it into the pixel. */

	uint64_t max = ((uint64)1 << mask_size) - 1;
	return(uint32)((value * max / 255) << mask_shift);
}

uint32 
fb_pixel(struct limine_framebuffer *fb, uint8 red, uint8 blue, uint8 green)
{
	// Build an 8-bit pixel. 

	return fb_channel (red, fb->red_mask_size, fb->red_mask_shift)
		| fb_channel (blue, fb->blue_mask_size, fb->blue_mask_shift)
		| fb_channel (green, fb->green_mask_size, fb->green_mask_shift);
}

void 
put_pixel(struct limine_framebuffer *fb)
{
	volatile uint32_t *Pfb = fb->address;

	for(size_t i = 0; i < fb->height; i++) {
		for(size_t j = 0; j < fb->width; j++) {
			uint8 red = i * 255 / fb->height;
			uint8 blue = j * 120 / fb->width;
			uint8 green = i * 50 / fb->height;
			
			Pfb[i * (fb->pitch / 4) + j] = fb_pixel(fb, red, blue, green);	
		}
	}
}
