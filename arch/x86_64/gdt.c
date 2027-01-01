#include "gdt.h"

struct gdt_entry gdt_entries[5];
struct gdtr g;

extern void load_gdt(void *gdt_address);

void 
init_gdt(void)
{
	g.limit = (sizeof(struct gdt_entry) * 5) - 1;
	g.base = &gdt_entries;
	set_gdt_entries(0, 0, 0x00000000, 0, 0);
	set_gdt_entries(1, 0, 0xFFFFF, 0x9A, 0xA0);
	set_gdt_entries(2, 0, 0xFFFFF, 0x92, 0xC0);
	set_gdt_entries(3, 0, 0xFFFFF, 0xF2, 0xC0);
	set_gdt_entries(4, 0, 0xFFFFF, 0xFA, 0xA0);
	load_gdt(&g);
}

void 
set_gdt_entries(uint32 i, uint32 base, uint32 limit, 
		uint8 access_byte, uint8 flags)
{
	gdt_entries[i].base_low = (base & 0xFFFFF);
	gdt_entries[i].base_middle = (base >> 16) & 0xFF;
	gdt_entries[i].base_high = (base >> 24) & 0xFF;
	gdt_entries[i].limit = (limit & 0xFFFFF);
	gdt_entries[i].flags = (limit >> 16) & 0x0F;
	gdt_entries[i].flags |= (flags) & 0xF0;
	gdt_entries[i].access_byte = access_byte;
}
