#ifndef SERIAL_H
#define SERIAL_H

#include <lib/types/int.h>

uint8 init_serial(void);
char read_serial(void);
void write_char_serial(const char charcter);
void write_string_serial(const char *string);

#endif
