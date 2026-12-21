/* GPL-3.0 license only */
/* Copyright: someVeryCoolProgrammer 2026 */

#include <stddef.h>
#include <stdint.h>
#include <stdnoreturn.h>

#include <bootloader/limine.h>
#include <drivers/fb.h>

__attribute__((used, section(".limine_requests")))
static volatile uint64 limine_base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request limine_fb_request = {
	.id = LIMINE_FRAMEBUFFER_REQUEST_ID,
	.revision = 0
}; 

__attribute__((used, section(".limine_requests_start")))
static uint64 volatile limine_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static uint64 volatile limine_end_marker[] = LIMINE_REQUESTS_END_MARKER; 

static noreturn void 
halt(void) {
	for (;;) {
		asm("hlt");
	}	
}

void
kernel_main(void)
{
	if(!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision)) {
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
