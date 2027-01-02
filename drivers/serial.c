#include "serial.h"

extern uint8 in_byte(uint16 PORT);
extern void out_byte(uint16 PORT, uint8 bits); 

#define COM1_PORT 0x3F8
#define TEST_COM_PORT_BIT 0xFF

uint8
init_serial(void)
{
	out_byte(COM1_PORT + 1, 0x00);
	out_byte(COM1_PORT + 3, 0x80);
	out_byte(COM1_PORT + 0, 0x03);
	out_byte(COM1_PORT + 1, 0x00);
	out_byte(COM1_PORT + 3, 0x03);
	out_byte(COM1_PORT + 2, 0xC7);
	out_byte(COM1_PORT + 4, 0x0B);
	out_byte(COM1_PORT + 4, 0x1E);
	out_byte(COM1_PORT + 0, TEST_COM_PORT_BIT);
	if(in_byte(COM1_PORT + 0) != TEST_COM_PORT_BIT) {
		return 1;
	}
	out_byte(COM1_PORT + 4, 0x0F);
	return 0;
}

static uint8
serial_status(void)
{
	return in_byte(COM1_PORT + 5) & 1;
}

char
read_serial(void)
{
	while(serial_status() == 0);
	return in_byte(COM1_PORT);
}

static uint8 
is_transmit_empty(void)
{
	return in_byte(COM1_PORT + 5) & 0x20;
}

void
write_char_serial(const char charcter)
{
	while(is_transmit_empty() == 0);
	out_byte(COM1_PORT, charcter);
}

void
write_string_serial(const char *string)
{
	static uint8 i = 0;	
	while(*string) {	
		if(string[i] == '\n') {
			break;
		}
		write_char_serial(string[i]);
		i++;	
	}
}
