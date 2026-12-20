#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdnoreturn.h>

#include "../bootloader/limine.h"

__attribute__((used, section(".limine_requests"))) 
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

// fb stands for: framebuffer.
__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request limine_fb_request = {
	.id = LIMINE_FRAMEBUFFER_REQUEST_ID,
	.revision = 0
}; 

__attribute__((used, section(".limine_requests_start")))
static uint64_t volatile limine_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static uint64_t volatile limine_end_marker[] = LIMINE_REQUESTS_END_MARKER; 



static uint64_t 
fb_channel(uint8_t value, uint8_t mask_size, uint8_t mask_shift)
{
	/* Scale 8-bit colours into the framebuffer given by limine
	 * and move it into the pixel. */

	uint64_t max = ((uint64_t)1 << mask_size) - 1;
	return(uint32_t)((value * max / 255) << mask_shift);
}

static uint32_t 
fb_pixel(struct limine_framebuffer *fb, uint8_t red, uint8_t blue, uint8_t green)
{
	// Build an 8-bit pixel. 

	return fb_channel (red, fb->red_mask_size, fb->red_mask_shift)
		| fb_channel (blue, fb->blue_mask_size, fb->blue_mask_shift)
		| fb_channel (green, fb->green_mask_size, fb->green_mask_shift);
}

static void 
put_pixel(struct limine_framebuffer *fb)
{
	volatile uint32_t *Pfb = fb->address;

	for(size_t i = 0; i < fb->height; i++) {
		for(size_t j = 0; j < fb->width; j++) {
			// I know this pattern looks ugly.	
			uint8_t red = i * 255 / fb->height;
			uint8_t blue = j * 255 / fb->width;
			uint8_t green = i * 255 / fb->height;
			
			Pfb[i * (fb->pitch / 4) + j] = fb_pixel(fb, red, blue, green);	
		}
	}
}

static noreturn void 
halt(void) {
	for (;;) {
		asm("hlt");
	}	
}

void
kernel_main(void)
{
	if(LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
		halt();
	}

	if(limine_fb_request.response == NULL || limine_fb_request.response->framebuffer_count < 1) {
		halt();
	}

	for(size_t i = 0; i < limine_fb_request.response->framebuffer_count; i++) {
		struct limine_framebuffer *limine_fb = limine_fb_request.response->framebuffers[i];

		if (limine_fb->memory_model != LIMINE_FRAMEBUFFER_RGB || limine_fb->bpp != 32) {
			halt();
		}
		
		put_pixel(limine_fb);
	}
	halt();
}
