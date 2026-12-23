/* GPL-3.0 license only */
/* Copyright: someVeryCoolProgrammer 2026 */

#ifndef PRINT_H
#define PRINT_H

#include <bootloader/limine.h>

int write_char(struct limine_framebuffer *fb, uint32 x, uint32 y, const char character, uint8 r, uint8 g, uint8 b);
int write_string(struct limine_framebuffer *fb, uint32 x, uint32 y, const char *string, uint8 r, uint8 g, uint8 b);

#endif
