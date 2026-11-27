; GPL-3.0 license only. Copyright (c) 2026 someVeryCoolProgrammer.
; Credit to https://www.youtube.com/watch?v=9t-SPC7Tczc&list=PLFjM7v6KGMpiH2G-kT781ByCNC_0pKpPN&index=1 for code.

org 0x7c00
bits 16

%define nl 0x0D, 0x0A

jmp short start
nop

bdp_oem:			db 'MSWIN4.1'
bdp_bytes:			dw 512
bdp_sectors_per_chunk:		db 1
bdp_reserved_sectors:		dw 1
bdp_fat_count:			db 2
bdp_dir_entries_count:		dw 0E0h
bdp_total_sectors:		dw 2880
bdp_media_descriptor_type:	db 0F0h
bdp_sectors_per_fat:		dw 9
bdp_sectors_per_track:		dw 18
bdp_head:			dw 2
bdp_hidden_sectors:		dd 0
dbp_large_sectors:		dd 0

; ebr = Extended boot record
ebr_drive_number:		db 0
				db 0
ebr_signiture:			db 29h
ebr_volume_id:			db 12h, 34h, 56h, 76h
ebr_volume_label:		db 'myth os    '
ebr_system_id:			db 'FAT12    '

start:
    jmp main

puts:
    ;Prints chars to the screen
    ;Args:
    ;    - ds-si points to string
    push si
    push ax

.loop:
    lodsb
    or al, al
    jz .done
    
    mov ah, 0x0e
    int 0x10
    
    jmp .loop

.done:
    pop ax
    pop si
    ret

main:
    mov ax, 0
    mov ds, ax
    mov es, ax

    mov ss, ax
    mov sp, 0x7c00
    
    mov si, welcome_message 
    call puts

    hlt

.halt:
    jmp .halt

welcome_message: db "Welcome to myth os!", nl, 0

times 510-($-$$) db 0
dw 0AA55h
