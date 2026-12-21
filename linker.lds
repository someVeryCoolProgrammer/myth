/* GPL-3.0 License Only */
 /* Copyright someVeryCoolProgrammer 2026 */

OUTPUT_FORMAT(elf64-x86-64)

ENTRY(kernel_main)

PHDRS
{
	limine_requests PT_LOAD FLAGS(0x06);
	text PT_LOAD FLAGS(0x05);
	rodata PT_LOAD FLAGS(0x04);
	data PT_LOAD FLAGS(0x6);
}

SECTIONS
{
	/* We want to be placed in the top most 2GiB of memory space.
	 * This address is the start of those last 2Gibs. Removing this 
	 * will cause limine to throw: Lower half PHDRs are not allowed. */
	. = 0xffffffff80000000;
	
	.limine_requests : {
		KEEP(*(.limine_requests_start))
		KEEP(*(.limine_requests))
		KEEP(*(.limine_requests_end))
	} :limine_requests

	. = ALIGN(CONSTANT(MAXPAGESIZE));

	.text : {
		*(.text .text.*)
	} :text

	. = ALIGN(CONSTANT(MAXPAGESIZE));
	
	.rodata : {
		*(.rodata .rodata.*)
	} :rodata
	
	. = ALIGN(CONSTANT(MAXPAGESIZE));

	.data : {
		*(.data .data.*)
	} :data	

	.bss : {
		*(.bss .bss.*)
	} :data
}
