#include <stddef.h>
#include <stdnoreturn.h>

#include <bootloader/limine.h>
#include "../drivers/fb.h"
#include "../arch/x86_64/gdt.h"
#include <lib/types/int.h>
#include "../lib/logging/print.h"
#include "../drivers/serial.h"

__attribute__((used, section(".limine_requests"))) static volatile uint64
    limine_base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((
    used,
    section(
	".limine_requests"))) static volatile struct limine_framebuffer_request
    limine_fb_request = {.id = LIMINE_FRAMEBUFFER_REQUEST_ID, .revision = 0};

__attribute__((
    used,
    section(
	".limine_requests_start"))) static uint64 volatile limine_start_marker
    [] = LIMINE_REQUESTS_START_MARKER;

__attribute__((
    used,
    section(
	".limine_requests_end"))) static uint64 volatile limine_end_marker[] =
    LIMINE_REQUESTS_END_MARKER;

static noreturn void
halt(void)
{
	asm volatile("cli");
	for (;;) {
		asm volatile("hlt");
	}
}

/* This function is here instead of fb.c because this function should never be
 * used other than being called once in kmain.c. */
static void
draw_screen(struct limine_framebuffer *fb, uint8 r, uint8 g, uint8 b)
{
	volatile uint32 *Pfb = fb->address;

	for (size_t i = 0; i < fb->height; i++) {
		for (size_t j = 0; j < fb->width; j++) {
			uint8 red = fb->width * r / fb->height;
			uint8 green = fb->width * g / fb->height;
			uint8 blue = fb->width * b / fb->height;

			Pfb[i * (fb->pitch / 4) + j] =
			    fb_pixel(fb, red, green, blue);
		}
	}
}

void
kernel_main(void)
{
	if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision)) {
		halt();
	}
	if (limine_fb_request.response == NULL ||
	    limine_fb_request.response->framebuffer_count < 1) {
		halt();
	}
	static const char *welcome_message = "Welcome to myth OS!";
	for (size_t i = 0; i < limine_fb_request.response->framebuffer_count;
	     i++) {
		struct limine_framebuffer *limine_fb =
		    limine_fb_request.response->framebuffers[i];
		if (limine_fb->memory_model != LIMINE_FRAMEBUFFER_RGB ||
		    limine_fb->bpp != 32) {
			halt();
		}
		draw_screen(limine_fb, 0, 0, 0);
		if(write_string(limine_fb, 540, 30, welcome_message, 255, 255,
				 255) == 1) {
			write_string_serial("write_string function returned one.\n");	
		}
	}
	if(init_serial() == 1) {
		halt();
	}
	init_gdt();
	halt();
}
