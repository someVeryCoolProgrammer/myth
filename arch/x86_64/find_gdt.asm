global load_gdt
load_gdt:
	lgdt [rdi]
	push 0x08 
	lea rax, [rel .reload_data_segments]
	push rax
	retfq
.reload_data_segments:
	mov ax, 0x10
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	mov ss, ax
	ret
