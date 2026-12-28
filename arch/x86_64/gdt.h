#ifndef GDT_H
#define GDT_H

#include <lib/types/int.h>

struct gdt_entry {
	uint16 limit;
	uint16 base_low;
	uint8 base_middle;
	uint8 access_bits;
	uint8 flags;
	uint8 base_high;
} __attribute__((packed));

struct gdtr {
	uint16 limit;
	void *base;
} __attribute__((packed));

void init_gdt(void);
void set_gdt_entries(uint32 i, uint32 base, uint32 limit, 
		     uint8 access_bits, uint8 remaining_flags);
#endif
